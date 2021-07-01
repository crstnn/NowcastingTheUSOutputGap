import flask
from flask import request
import populateDatabase
import pandas as pd
from sqlalchemy import create_engine

app = flask.Flask(__name__)

engine = create_engine(
    populateDatabase.URI,
    echo=False)

@app.route('/gap', methods=['GET'])
def mainData():
    return 'hello world'


@app.route('/tabularData/monthly', methods=['GET'])
def serveMontlyData():
    ret = ','.join(populateDatabase.MdfColumnNames)
    Mdf = pd.DataFrame(columns=populateDatabase.MdfColumnNames)
    Mdf = Mdf.read_sql(populateDatabase.monthlyDataTableName, con=engine, index_col='obsIndex',
                       coerce_float=True).sort_values('obsIndex')
    for index, row in Mdf.iterrows():
        ret += ','.join(row.values)

    return ret


@app.route('/tabularData/monthlySpread', methods=['GET'])
def serveMontlySpreadData():
    return 'hello world'


@app.route('/tabularData/quarterly', methods=['GET'])
def serveQuarterlyData():
    return 'hello world'
