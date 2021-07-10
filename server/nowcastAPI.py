import flask
import GLOBAL_VARS
import pandas as pd
from sqlalchemy import create_engine

app = flask.Flask(__name__)

engine = create_engine(
    GLOBAL_VARS.URI,
    echo=False)


@app.route('/test', methods=['GET'])
def test():
    return 'test'


def fetchAndConcatenateData(columnNames, tableName):
    ret = ''
    table = pd.read_sql_table(table_name=tableName, con=GLOBAL_VARS.URI, index_col='obsIndex')
    for index, row in table.iterrows():
        ret += ','.join(map(str, row.values)) + '<br>'
    return '<html><body>' + ','.join(columnNames) + '<br>' + ret + '</html></body>'


@app.route('/tabular-data/monthly', methods=['GET'])
def serveMontlyData():
    return fetchAndConcatenateData(GLOBAL_VARS.MdfColumnNames, GLOBAL_VARS.monthlyDataTableName)


@app.route('/tabular-data/monthly-spread', methods=['GET'])
def serveMontlySpreadData():
    return fetchAndConcatenateData(GLOBAL_VARS.MSdfColumnNames, GLOBAL_VARS.monthlySpreadDataTableName)


@app.route('/tabular-data/quarterly', methods=['GET'])
def serveQuarterlyData():
    return fetchAndConcatenateData(GLOBAL_VARS.QdfColumnNames, GLOBAL_VARS.quarterlyDataTableName)


@app.route('/tabular-data/gap', methods=['GET'])
def serveGapData():
    return fetchAndConcatenateData(GLOBAL_VARS.gapdfColumns, GLOBAL_VARS.gapTableName)
