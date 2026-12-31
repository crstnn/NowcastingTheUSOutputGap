"""The Cloud Run job: runs the nowcast on a SQLite file kept in Cloud Storage, then
publishes what the API in app.py answers as static files for the website to read. They
are pushed to a public GitHub repository, which serves them with GitHub Pages: unlike a
public bucket, that has no bill for traffic.

    /time-series-data/gap/?type=json  ->  time-series-data/gap.json
    /time-series-data/gap/?type=csv   ->  time-series-data/gap_data.csv  (the download's name)

Nothing is saved or published unless the whole nowcast succeeds.
"""
import os
import subprocess
import sys
import tempfile
from datetime import datetime, timezone
from pathlib import Path

DB_FILE = Path(tempfile.gettempdir()) / 'nowcast.sqlite'
os.environ['DATABASE_URI'] = f'sqlite:///{DB_FILE}'  # before app is imported: it connects then

from google.cloud import storage

import GLOBAL_VARS
from app import app, fetch_data_frame_from_database
from db_utils import create_db_engine
from do_nowcast_c_interface import perform_nowcast

DATASETS = ['time-series-data/monthly', 'time-series-data/monthly-spread', 'time-series-data/quarterly',
            'time-series-data/gap', 'time-series-data/monthly-indicators-last-4-months',
            'historical-data/available-quarters']
FORMATS = {'json': 'json', 'csv': 'csv', 'xml': 'xml', 'text': 'html'}  # the API's type: file extension


def api_files():
    """{file name: content} for everything the API serves"""
    urls = {'version.json': '/version', 'gap-all-data.json': '/gap-all-data/?type=json'}
    quarters = fetch_data_frame_from_database(GLOBAL_VARS.old_historical_quarters_table_name)['date']
    for file_type, extension in FORMATS.items():
        for dataset in DATASETS:
            urls[f'{dataset}.{extension}'] = f'/{dataset}/?type={file_type}'
        for quarter in quarters.str.removeprefix(GLOBAL_VARS.gap_historical_table_name_prefix):
            urls[f'historical-data/data-series/{quarter}.{extension}'] = \
                f'/historical-data/data-series/?type={file_type}&yearquarter={quarter}'

    client = app.test_client()
    files = {}
    for name, url in urls.items():
        response = client.get(url)
        if response.status_code != 200:
            raise RuntimeError(f'the API could not produce {name}')
        if 'Content-Disposition' in response.headers:  # a download: keep the name it is saved under
            name = f"{name.rpartition('/')[0]}/{response.headers['Content-Disposition'].partition('filename=')[2]}"
        files[name] = response.data
    return files


def publish(files):
    """Pushes the files to the data repository"""
    with tempfile.TemporaryDirectory() as folder:
        key, repo = Path(folder) / 'key', Path(folder) / 'repo'
        key.touch(mode=0o600)
        key.write_text(os.environ['DATA_DEPLOY_KEY'].strip() + '\n', newline='\n')
        known_hosts = Path(__file__).parent / 'github_known_hosts'
        env = {**os.environ, 'GIT_SSH_COMMAND': f'ssh -i "{key}" -o IdentitiesOnly=yes -o "UserKnownHostsFile={known_hosts}"'}

        def git(*args):
            subprocess.run(['git', *args], check=True, env=env)

        git('clone', '--depth=1', os.environ['DATA_REPO'], str(repo))
        for name, content in files.items():
            (repo / name).parent.mkdir(parents=True, exist_ok=True)
            (repo / name).write_bytes(content)
        git('-C', str(repo), 'add', '--all')
        git('-C', str(repo), '-c', 'user.name=Nowcast job', '-c', 'user.email=nowcast@outputgapnow.com',
            'commit', '--quiet', '--allow-empty', '-m', f'Nowcast {datetime.now(timezone.utc):%Y-%m-%d %H:%M} UTC')
        git('-C', str(repo), 'push', 'origin', 'HEAD')


def main():
    client = storage.Client()
    database = client.bucket(os.environ['STATE_BUCKET']).get_blob(DB_FILE.name)
    if database is None:
        raise RuntimeError(f'{DB_FILE.name} is not in the state bucket yet (see docs/google-cloud.md)')
    database.download_to_filename(DB_FILE)

    engine = create_db_engine()
    found_latest_sentiment = perform_nowcast(engine)
    engine.dispose()
    files = api_files()

    # Refused if another run has saved since the download, so neither run's results are lost
    database.upload_from_filename(DB_FILE, if_generation_match=database.generation)
    publish(files)
    print(f'published {len(files)} files')
    if not found_latest_sentiment:  # a failed run, so that the alert notices if it keeps happening
        sys.exit('Published, but without the latest consumer sentiment: TradingEconomics gave nothing')


if __name__ == '__main__':
    main()
