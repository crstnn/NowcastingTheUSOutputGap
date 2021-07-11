import flask
from flask import Response, jsonify, request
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

def fetchDataAsCSV(fileName, tableName):
    return Response(pd.read_sql_table(table_name=tableName, con=GLOBAL_VARS.URI, index_col='obsIndex').
                    to_csv(index = False, header = False),
       mimetype="text/csv",
       headers={"Content-disposition":
       "attachment; filename=" + fileName + ".csv"})


@app.route('/tabular-data/monthly/', methods=['GET'])
def serveMontlyDataCSV():
    typeF = request.args.get("type")
    if typeF == 'csv':
        return fetchDataAsCSV("monthly", GLOBAL_VARS.monthlyDataTableName)
    else:  # typeF == 'text'
        return fetchDataAsText(GLOBAL_VARS.MdfColumnNames, GLOBAL_VARS.monthlyDataTableName)

# @app.route('/test', methods=['GET'])
# def serveMontlyData2():
#     t = request.args.get("file-type")
#     return t

@app.route('/tabular-data/monthly-spread/', methods=['GET'])
def serveMontlySpreadData():
    typeF = request.args.get("type")
    if typeF == 'csv':
        return fetchDataAsCSV("monthly_spread", GLOBAL_VARS.monthlySpreadDataTableName)
    else:  # typeF == 'text'
        return fetchDataAsText(GLOBAL_VARS.MSdfColumnNames, GLOBAL_VARS.monthlySpreadDataTableName)


@app.route('/tabular-data/quarterly/', methods=['GET'])
def serveQuarterlyDataCSV():
    typeF = request.args.get("type")
    if typeF == 'csv':
        return fetchDataAsCSV("quarterly", GLOBAL_VARS.quarterlyDataTableName)
    else:  # typeF == 'text'
        return fetchDataAsText(GLOBAL_VARS.QdfColumnNames, GLOBAL_VARS.quarterlyDataTableName)


@app.route('/tabular-data/gap/', methods=['GET'])
def serveGapDataJSON():
    typeF = request.args.get("type")
    if typeF == 'json':
        return jsonify({'nowcast_run_UTC': '',
                            'observations': fetchDataAsJSON(GLOBAL_VARS.gapdfColumnNames, GLOBAL_VARS.gapTableName)
                            })
    else:  # typeF == 'text'
        return fetchDataAsText(GLOBAL_VARS.gapdfColumnNames, GLOBAL_VARS.gapTableName)

# @app.route('/gap/', methods=['GET'])
# def serveGapf():
#     filetype = Request.args["filetype"]
#     if filetype == 'json':
#         return jsonify({'nowcast_run_UTC': '',
#                             'observations': fetchDataAsJSON(GLOBAL_VARS.gapdfColumnNames, GLOBAL_VARS.gapTableName)
#                             })
#     return fetchDataAsText(GLOBAL_VARS.gapdfColumnNames, GLOBAL_VARS.gapTableName)
