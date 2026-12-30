"""The Cloud Run job: runs the nowcast on a SQLite file kept in Cloud Storage, then
publishes what the API in app.py answers as static files for the website to read.

    /time-series-data/gap/?type=csv  ->  time-series-data/gap.csv

Nothing is saved or published unless the whole nowcast succeeds.
"""
import base64
import hashlib
import os
import tempfile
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
FORMATS = ['json', 'csv', 'xml', 'text']


def api_responses():
    """{file name: the API's response} for everything the API serves"""
    urls = {'version.json': '/version', 'gap-all-data.json': '/gap-all-data/?type=json'}
    quarters = fetch_data_frame_from_database(GLOBAL_VARS.old_historical_quarters_table_name)['date']
    for file_type in FORMATS:
        for dataset in DATASETS:
            urls[f'{dataset}.{file_type}'] = f'/{dataset}/?type={file_type}'
        for quarter in quarters.str.removeprefix(GLOBAL_VARS.gap_historical_table_name_prefix):
            urls[f'historical-data/data-series/{quarter}.{file_type}'] = \
                f'/historical-data/data-series/?type={file_type}&yearquarter={quarter}'

    client = app.test_client()
    responses = {name: client.get(url) for name, url in urls.items()}
    failed = [name for name, response in responses.items() if response.status_code != 200]
    if failed:
        raise RuntimeError(f'the API could not produce {failed}')
    return responses


def publish(bucket, responses):
    """Uploads the files that changed, with the headers the API sends"""
    published = {blob.name: blob.md5_hash for blob in bucket.list_blobs()}
    for name, response in responses.items():
        if published.get(name) == base64.b64encode(hashlib.md5(response.data).digest()).decode():
            continue
        blob = bucket.blob(name)
        blob.cache_control = 'no-cache'  # otherwise public files can be an hour out of date
        blob.content_disposition = response.headers.get('Content-Disposition')
        blob.upload_from_string(response.data, content_type=response.headers['Content-Type'])
        print(f'published {name}')


def main():
    client = storage.Client()
    database = client.bucket(os.environ['STATE_BUCKET']).get_blob(DB_FILE.name)
    if database is None:
        raise RuntimeError(f'{DB_FILE.name} is not in the state bucket yet (see docs/google-cloud.md)')
    database.download_to_filename(DB_FILE)

    engine = create_db_engine()
    perform_nowcast(engine)
    engine.dispose()
    responses = api_responses()

    # Refused if another run has saved since the download, so neither run's results are lost
    database.upload_from_filename(DB_FILE, if_generation_match=database.generation)
    publish(client.bucket(os.environ['PUBLIC_BUCKET']), responses)


if __name__ == '__main__':
    main()
