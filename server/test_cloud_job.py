"""Runs the whole Cloud Run job offline: a stand-in for Cloud Storage, a local git
repository for the data one, the MATLAB test data instead of the scraper, and the real
compiled model. Needs git.

    python test_cloud_job.py      (in server/, with c/gap_calc.so or .dll built)
"""
import csv
import os
import shutil
import subprocess
import tempfile
from pathlib import Path
from types import SimpleNamespace
from unittest import mock

import pandas as pd

tempfile.tempdir = tempfile.mkdtemp()  # before cloud_job is imported: it keeps the database here

import cloud_job
import GLOBAL_VARS as G
import nowcast_base
import populate_database

DATA = Path(__file__).parent / 'c' / 'test'


class FakeDatabaseFile:
    """nowcast.sqlite in the state bucket"""
    generation = 1

    def __init__(self, content):
        self.content = content

    def download_to_filename(self, path):
        Path(path).write_bytes(self.content)

    def upload_from_filename(self, path, if_generation_match):
        assert if_generation_match == self.generation
        self.content = Path(path).read_bytes()


def seed(engine):
    for table, file, columns in [(G.monthly_table_name, 'monthly_data.csv', G.m_df_column_names),
                                 (G.monthly_spread_table_name, 'monthly_spread_data.csv', G.m_s_df_column_names),
                                 (G.quarterly_table_name, 'quarterly_data.csv', G.q_df_column_names)]:
        pd.read_csv(DATA / 'data' / file, names=columns, float_precision='round_trip') \
            .set_index('date').to_sql(table, engine)
    pd.DataFrame([['historicalGap2021.75']], columns=['date']) \
        .to_sql(G.old_historical_quarters_table_name, engine, index_label='index')
    pd.DataFrame([['2021-12-31', 0.5, '2021Q4']], columns=G.gap_historical_df_column_names) \
        .set_index('date').to_sql('historicalGap2021.75', engine)


def fake_scrape(engine):
    pd.DataFrame([['1969-12-01', '1970-11-01']], columns=G.recs_df_column_names) \
        .to_sql(G.recessions_table_name, engine, if_exists='replace', index_label='index')
    nowcast_base.update_singleton_update_time(engine, pd.Timestamp('2026-12-30 20:30:13', tz='UTC'),
                                              G.latest_data_update_singleton_table_name)
    return True


def main():
    engine = cloud_job.create_db_engine()
    seed(engine)
    engine.dispose()
    before = cloud_job.DB_FILE.read_bytes()
    database = FakeDatabaseFile(before)
    client = SimpleNamespace(bucket=lambda name: SimpleNamespace(get_blob=lambda name: database))

    data_repo = str(Path(tempfile.gettempdir()) / 'data.git')
    subprocess.run(['git', 'init', '--quiet', '--bare', '--initial-branch=main', data_repo], check=True)

    def git(*args):
        return subprocess.run(['git', '-C', data_repo, *args], check=True, capture_output=True).stdout.decode()

    with mock.patch.dict(os.environ, STATE_BUCKET='state', DATA_REPO=data_repo, DATA_DEPLOY_KEY='unused'), \
            mock.patch.object(cloud_job.storage, 'Client', return_value=client):
        # A run that fails part way changes nothing
        with mock.patch.object(populate_database, 'scrape_data', side_effect=RuntimeError('FRED is down')):
            try:
                cloud_job.main()
            except RuntimeError as e:
                assert str(e) == 'FRED is down'
            else:
                raise AssertionError('the job hid a failed scrape')
        assert database.content == before and git('branch') == ''

        with mock.patch.object(populate_database, 'scrape_data', fake_scrape):
            cloud_job.main()
            assert database.content != before

        # Without the latest consumer sentiment it still publishes, on top of the first run, but reports a failure
        with mock.patch.object(populate_database, 'scrape_data', lambda engine: fake_scrape(engine) and False):
            try:
                cloud_job.main()
            except SystemExit as e:
                assert 'TradingEconomics' in str(e)
            else:
                raise AssertionError('the job hid the missing consumer sentiment')
    assert git('log', '--format=%an').splitlines() == ['Nowcast job'] * 2

    published = git('ls-tree', '-r', '--name-only', 'main').split()
    # The past quarters too, and downloads under the names the API gives them
    assert {'gap-all-data.json', 'version.json', 'historical-data/data-series/2021.75.json',
            'historical-data/data-series/historical_nowcasts_2021Q4.csv'} <= set(published)

    gap = git('show', 'main:time-series-data/gap_data.csv')
    got = [float(row[1]) for row in csv.reader(gap.splitlines()) if row]
    expected = [float(line) for line in (DATA / 'expected_gap.csv').read_text().split()]
    assert len(got) == len(expected) and all(abs(g - e) <= 1e-9 * abs(e) for g, e in zip(got, expected))

    # What SQLite would lose without help: the time zone, and digits in a column that also has "None"
    assert '2026-12-30 20:30:13+00:00' in git('show', 'main:time-series-data/monthly.html')
    engine = cloud_job.create_db_engine()
    last_4 = pd.read_sql_table(G.last_4_months_disp_results_table_name, engine)
    monthly = pd.read_sql_table(G.monthly_table_name, engine)
    engine.dispose()
    change = pd.to_numeric(monthly['INDPRO']).pct_change(fill_method=None).iloc[-4] * 100
    assert last_4['INDPROPERC'].iloc[0] == str(change)
    print(f'PASS: {len(published)} files published')


if __name__ == '__main__':
    try:
        main()
    finally:
        shutil.rmtree(tempfile.tempdir, ignore_errors=True)
