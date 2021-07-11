import flask
from flask import request, jsonify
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


def fetchDataAsText(columnNames, tableName):
    ret = ''
    table = pd.read_sql_table(table_name=tableName, con=GLOBAL_VARS.URI, index_col='obsIndex')
    for index, row in table.iterrows():
        ret += ','.join(map(str, row.values)) + '<br>'
    return '<html><body>' + ','.join(columnNames) + '<br>' + ret + '</html></body>'


def fetchDataAsJSON(columnNames, tableName):
    table = pd.read_sql_table(table_name=tableName, con=GLOBAL_VARS.URI, index_col='obsIndex')
    d = dict()
    for index, row in table.iterrows():
        r = map(str, row.values)
        d[index] = dict(zip(columnNames, r))
    return d

print(fetchDataAsJSON(GLOBAL_VARS.gapdfColumns, GLOBAL_VARS.gapTableName)[2])

@app.route('/tabular-data/monthly/', methods=['GET'])
def serveMontlyData():
    return fetchDataAsText(GLOBAL_VARS.MdfColumnNames, GLOBAL_VARS.monthlyDataTableName)


@app.route('/tabular-data/monthly-spread/', methods=['GET'])
def serveMontlySpreadData():
    return fetchDataAsText(GLOBAL_VARS.MSdfColumnNames, GLOBAL_VARS.monthlySpreadDataTableName)


@app.route('/tabular-data/quarterly/', methods=['GET'])
def serveQuarterlyData():
    return fetchDataAsText(GLOBAL_VARS.QdfColumnNames, GLOBAL_VARS.quarterlyDataTableName)


@app.route('/tabular-data/gap/', methods=['GET', 'POST'])
def serveGapData():
    t = request.args.get('file-type')
    if t == 'json':
        return jsonify({'nowcast_run_UTC': '',
                        'observations': fetchDataAsJSON(GLOBAL_VARS.gapdfColumns, GLOBAL_VARS.gapTableName)
                        })
    return fetchDataAsText(GLOBAL_VARS.gapdfColumns, GLOBAL_VARS.gapTableName)
