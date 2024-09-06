import os

from dotenv import load_dotenv
from sqlalchemy import create_engine


def DATABASE_URI():
    if 'IS_PROD' in os.environ:
        print("flask_prod")
        db_uri = os.environ['DATABASE_URL']
    else:
        print("flask_dev")
        load_dotenv()
        db_uri = os.getenv('DATABASE_URI')

    if db_uri.startswith('postgres://'):
        db_uri = db_uri.replace("postgres://", "postgresql://", 1)

    return db_uri


def create_db_engine(echo=False, **db_params):
    return create_engine(
        DATABASE_URI(),
        echo=echo,
        **db_params
    ).execution_options(autocommit=True)
