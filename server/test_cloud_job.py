"""Runs the whole Cloud Run job offline: a stand-in for Cloud Storage, the MATLAB test
data instead of the scraper, and the real compiled model.

    python test_cloud_job.py      (in server/, with c/gap_calc.so or .dll built)
"""
import base64
import csv
import hashlib
import os
import shutil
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


class FakeBucket:
    def __init__(self):
        self.files, self.uploads = {}, []

    def list_blobs(self):
        return [SimpleNamespace(name=name, md5_hash=base64.b64encode(hashlib.md5(blob.content).digest()).decode())
                for name, blob in self.files.items()]

    def get_blob(self, name):
        return self.files.get(name)

    def blob(self, name):
        return FakeBlob(self, name)


class FakeBlob:
    def __init__(self, bucket, name, content=b''):
        self.bucket, self.name, self.content, self.generation = bucket, name, content, 1

    def download_to_filename(self, path):
        Path(path).write_bytes(self.content)

    def upload_from_filename(self, path, if_generation_match):
        assert if_generation_match == self.generation
        self.upload_from_string(Path(path).read_bytes(), None)

    def upload_from_string(self, content, content_type):
        self.content, self.content_type = content, content_type
        self.bucket.files[self.name] = self
        self.bucket.uploads.append(self.name)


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


def main():
    engine = cloud_job.create_db_engine()
    seed(engine)
    engine.dispose()
    state, public = FakeBucket(), FakeBucket()
    before = cloud_job.DB_FILE.read_bytes()
    state.files['nowcast.sqlite'] = FakeBlob(state, 'nowcast.sqlite', before)
    client = SimpleNamespace(bucket={'state': state, 'public': public}.get)

    with mock.patch.dict(os.environ, STATE_BUCKET='state', PUBLIC_BUCKET='public'), \
            mock.patch.object(cloud_job.storage, 'Client', return_value=client):
        # A run that fails part way changes nothing
        with mock.patch.object(populate_database, 'scrape_data', side_effect=RuntimeError('FRED is down')):
            try:
                cloud_job.main()
            except RuntimeError as e:
                assert str(e) == 'FRED is down'
            else:
                raise AssertionError('the job hid a failed scrape')
        assert state.uploads == public.uploads == []

        with mock.patch.object(populate_database, 'scrape_data', fake_scrape):
            cloud_job.main()
    assert state.uploads == ['nowcast.sqlite'] and state.files['nowcast.sqlite'].content != before

    gap = public.files['time-series-data/gap.csv']
    got = [float(row[1]) for row in csv.reader(gap.content.decode().splitlines()) if row]
    expected = [float(line) for line in (DATA / 'expected_gap.csv').read_text().split()]
    assert len(got) == len(expected) and all(abs(g - e) <= 1e-9 * abs(e) for g, e in zip(got, expected))
    assert (gap.content_type, gap.content_disposition, gap.cache_control) == \
           ('text/csv; charset=utf-8', 'attachment; filename=gap_data.csv', 'no-cache')

    assert public.files['gap-all-data.json'].content_type == 'application/json'
    assert 'historical-data/data-series/2021.75.json' in public.files  # the past quarters too
    # What SQLite would lose without help: the time zone, and digits in a column that also has "None"
    assert b'2026-12-30 20:30:13+00:00' in public.files['time-series-data/monthly.text'].content
    engine = cloud_job.create_db_engine()
    last_4 = pd.read_sql_table(G.last_4_months_disp_results_table_name, engine)
    monthly = pd.read_sql_table(G.monthly_table_name, engine)
    engine.dispose()
    change = pd.to_numeric(monthly['INDPRO']).pct_change(fill_method=None).iloc[-4] * 100
    assert last_4['INDPROPERC'].iloc[0] == str(change)

    # Publishing the same thing again uploads nothing
    public.uploads.clear()
    cloud_job.publish(public, {name: SimpleNamespace(data=blob.content) for name, blob in public.files.items()})
    assert public.uploads == []
    print(f'PASS: {len(public.files)} files published')


if __name__ == '__main__':
    try:
        main()
    finally:
        shutil.rmtree(tempfile.tempdir, ignore_errors=True)
