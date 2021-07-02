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

def fetchAndConcatenateData(tableName):
    ret = '<html><body>'
    table = pd.read_sql_table(table_name=tableName, con=populateDatabase.URI, index_col='obsIndex')
    for index, row in table.iterrows():
        ret += ','.join(map(str, row.values)) + '<br>'
    return ret + '</html></body>'

@app.route('/tabularData/monthly', methods=['GET'])
def serveMontlyData():
    return ','.join(populateDatabase.MdfColumnNames) + '<br>' + \
           fetchAndConcatenateData(populateDatabase.monthlyDataTableName)

print(serveMontlyData())

@app.route('/tabularData/monthlySpread', methods=['GET'])
def serveMontlySpreadData():
    return ','.join(populateDatabase.MSdfColumnNames) + '<br>' + \
           fetchAndConcatenateData(populateDatabase.monthlySpreadDataTableName)


@app.route('/tabularData/quarterly', methods=['GET'])
def serveQuarterlyData():
    return ','.join(populateDatabase.MSdfColumnNames) + '<br>' + fetchAndConcatenateData(
        populateDatabase.quarterlyDataTableName)
