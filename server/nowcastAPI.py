import random

import flask
from flask import request
import populateDatabase
import pandas as pd
from sqlalchemy import create_engine

app = flask.Flask(__name__)

engine = create_engine(
    populateDatabase.URI,
    echo=False)

count = 0

@app.route('/gap', methods=['GET'])
def mainData():
    return 'hello world'


def fetchAndConcatenateData(columnNames, tableName):
    ret = '<html><body>'
    table = pd.read_sql_table(table_name=tableName, con=populateDatabase.URI, index_col='obsIndex')
    r = random.randrange(0, 50000)
    for index, row in table.iterrows():
        ret += ','.join(map(str, row.values)) + '<br>'
    return ','.join(columnNames) + str(r) + '<br>' + ret + '</html></body>'


@app.route('/tabularData/monthly', methods=['GET'])
def serveMontlyData():
    return fetchAndConcatenateData(populateDatabase.MdfColumnNames, populateDatabase.monthlyDataTableName)


@app.route('/tabularData/monthlySpread', methods=['GET'])
def serveMontlySpreadData():
    return fetchAndConcatenateData(populateDatabase.MSdfColumnNames, populateDatabase.monthlySpreadDataTableName)


@app.route('/tabularData/quarterly', methods=['GET'])
def serveQuarterlyData():
    return fetchAndConcatenateData(populateDatabase.QdfColumnNames, populateDatabase.quarterlyDataTableName)
