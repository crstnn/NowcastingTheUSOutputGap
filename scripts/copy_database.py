"""Copy the Postgres database into a SQLite file, and check every table arrived unchanged.

    python scripts/copy_database.py nowcast.sqlite

Reads the Postgres address from the DATABASE_URL environment variable and only reads
from it. Needed once, for the move to Google Cloud (docs/google-cloud.md).
"""
import os
import sys

import pandas as pd
from sqlalchemy import create_engine, inspect

if len(sys.argv) != 2 or os.path.exists(sys.argv[1]):
    sys.exit('usage: python scripts/copy_database.py <new file>  (it must not exist yet)')

postgres = create_engine(os.environ['DATABASE_URL'].replace('postgres://', 'postgresql://', 1))
sqlite = create_engine(f'sqlite:///{sys.argv[1]}')

tables = inspect(postgres).get_table_names()
for table in tables:
    original = pd.read_sql_table(table, postgres)
    for column in original.select_dtypes('datetimetz'):
        original[column] = original[column].dt.tz_convert(None)  # SQLite has no time zones: keep UTC
    original.to_sql(table, sqlite, index=False)
    pd.testing.assert_frame_equal(pd.read_sql_table(table, sqlite), original, check_exact=True)
    print(f'{table}: {len(original)} rows')
print(f'{len(tables)} tables copied, all identical')
