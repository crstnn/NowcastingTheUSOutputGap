import flask
from flask import Response, jsonify, request
import GLOBAL_VARS
import pandas as pd
from sqlalchemy import create_engine
import dicttoxml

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


def fetchDataAsDict(columnNames, tableName):
    table = pd.read_sql_table(table_name=tableName, con=GLOBAL_VARS.URI, index_col='obsIndex')
    d = dict()
    for index, row in table.iterrows():
        r = map(str, row.values)
        d[str(index)] = dict(zip(columnNames, r))
    return d


def fetchDataAsCSV(fileName, tableName):
    return Response(pd.read_sql_table(table_name=tableName, con=GLOBAL_VARS.URI, index_col='obsIndex').
                    to_csv(index=False, header=False),
                    mimetype="text/csv",
                    headers={"Content-disposition":
                                 "attachment; filename=" + fileName + ".csv"})


def fetchData(typeF, text, dict=None, csv=None):
    if typeF == 'json' and dict is not None:
        return jsonify(dict)
    elif typeF == 'xml' and dict is not None:
        return dicttoxml.dicttoxml(dict)
    elif typeF == 'csv' and csv is not None:
        return csv
    else:  # typeF == 'text'
        return text


@app.route('/time-series-data/monthly/', methods=['GET'])
def serveMontlyData():
    return fetchData(typeF=request.args.get("type"),
              text=fetchDataAsText(GLOBAL_VARS.MdfColumnNames, GLOBAL_VARS.monthlyDataTableName),
              dict=fetchDataAsDict(GLOBAL_VARS.QdfColumnNames, GLOBAL_VARS.quarterlyDataTableName),
              csv=fetchDataAsCSV("monthly", GLOBAL_VARS.monthlyDataTableName))


@app.route('/time-series-data/monthly-spread/', methods=['GET'])
def serveMontlySpreadData():
    return fetchData(typeF=request.args.get("type"),
              text=fetchDataAsText(GLOBAL_VARS.MSdfColumnNames, GLOBAL_VARS.monthlySpreadDataTableName),
              csv=fetchDataAsCSV("monthly_spread", GLOBAL_VARS.monthlySpreadDataTableName),
              dict=fetchDataAsDict(GLOBAL_VARS.QdfColumnNames, GLOBAL_VARS.quarterlyDataTableName))


@app.route('/time-series-data/quarterly/', methods=['GET'])
def serveQuarterlyData():
    return fetchData(typeF=request.args.get("type"),
              text=fetchDataAsText(GLOBAL_VARS.QdfColumnNames, GLOBAL_VARS.quarterlyDataTableName),
              csv=fetchDataAsCSV("quarterly", GLOBAL_VARS.quarterlyDataTableName),
              dict=fetchDataAsDict(GLOBAL_VARS.QdfColumnNames, GLOBAL_VARS.quarterlyDataTableName))


@app.route('/time-series-data/gap/', methods=['GET'])
def serveGapData():
    return fetchData(typeF=request.args.get("type"),
              text=fetchDataAsText(GLOBAL_VARS.gapdfColumnNames, GLOBAL_VARS.gapTableName),
              dict={'nowcast_run_UTC': '',
                    'observations': fetchDataAsDict(GLOBAL_VARS.gapdfColumnNames, GLOBAL_VARS.gapTableName)
                    },
              csv=fetchDataAsCSV("gap", GLOBAL_VARS.gapTableName))

# @app.route('/gap/', methods=['GET'])
# def serveGapf():
#     filetype = Request.args["filetype"]
#     if filetype == 'json':
#         return jsonify({'nowcast_run_UTC': '',
#                             'observations': fetchDataAsJSON(GLOBAL_VARS.gapdfColumnNames, GLOBAL_VARS.gapTableName)
#                             })
#     return fetchDataAsText(GLOBAL_VARS.gapdfColumnNames, GLOBAL_VARS.gapTableName)
