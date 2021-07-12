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


def fetchProcessingDateTime(columnNames, tableName):
    table = pd.read_sql_table(table_name=tableName, con=GLOBAL_VARS.URI, index_col='obsIndex')
    return table[columnNames[0]].iloc[0]

def fetchDataAsText(columnNames, tableName, latestRunUTC):
    ret = ''
    table = pd.read_sql_table(table_name=tableName, con=GLOBAL_VARS.URI, index_col='obsIndex')
    for index, row in table.iterrows():
        ret += ','.join(map(str, row.values)) + '<br>'
    return '<html><body>' + ','.join(columnNames) + " || Latest Run (UTC): " + latestRunUTC + " " + '<br>' + ret + '</html></body>'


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
    latestRunUTC = fetchProcessingDateTime(GLOBAL_VARS.LUDdfColumnNames,
                                           GLOBAL_VARS.latestDataUpdateSingletonTableName)
    return fetchData(typeF=request.args.get("type"),
              text=fetchDataAsText(GLOBAL_VARS.MdfColumnNames, GLOBAL_VARS.monthlyDataTableName, latestRunUTC),
              csv=fetchDataAsCSV("monthly", GLOBAL_VARS.monthlyDataTableName),
              dict={'latest_run_UTC': latestRunUTC,
                    'observations': fetchDataAsDict(GLOBAL_VARS.MdfColumnNames, GLOBAL_VARS.monthlyDataTableName)})


@app.route('/time-series-data/monthly-spread/', methods=['GET'])
def serveMontlySpreadData():
    latestRunUTC = fetchProcessingDateTime(GLOBAL_VARS.LUDdfColumnNames,
                                           GLOBAL_VARS.latestDataUpdateSingletonTableName)
    return fetchData(typeF=request.args.get("type"),
              text=fetchDataAsText(GLOBAL_VARS.MSdfColumnNames, GLOBAL_VARS.monthlySpreadDataTableName, latestRunUTC),
              csv=fetchDataAsCSV("monthly_spread", GLOBAL_VARS.monthlySpreadDataTableName),
              dict={'latest_run_UTC': latestRunUTC,
                    'observations': fetchDataAsDict(GLOBAL_VARS.MSdfColumnNames, GLOBAL_VARS.monthlySpreadDataTableName)})


@app.route('/time-series-data/quarterly/', methods=['GET'])
def serveQuarterlyData():
    latestRunUTC = fetchProcessingDateTime(GLOBAL_VARS.LUDdfColumnNames,
                                           GLOBAL_VARS.latestDataUpdateSingletonTableName)
    return fetchData(typeF=request.args.get("type"),
              text=fetchDataAsText(GLOBAL_VARS.QdfColumnNames, GLOBAL_VARS.quarterlyDataTableName, latestRunUTC),
              csv=fetchDataAsCSV("quarterly", GLOBAL_VARS.quarterlyDataTableName),
              dict={'latest_run_UTC': latestRunUTC,
                    'observations': fetchDataAsDict(GLOBAL_VARS.QdfColumnNames, GLOBAL_VARS.quarterlyDataTableName)})


@app.route('/time-series-data/gap/', methods=['GET'])
def serveGapData():
    latestRunUTC = fetchProcessingDateTime(GLOBAL_VARS.LUNdfColumnNames,
                                           GLOBAL_VARS.latestNowcasterUpdateSingletonTableName)
    return fetchData(typeF=request.args.get("type"),
              text=fetchDataAsText(GLOBAL_VARS.gapdfColumnNames, GLOBAL_VARS.gapTableName, latestRunUTC),
              dict={'latest_run_UTC': latestRunUTC,
                    'observations': fetchDataAsDict(GLOBAL_VARS.gapdfColumnNames, GLOBAL_VARS.gapTableName)
                    },
              csv=fetchDataAsCSV("gap", GLOBAL_VARS.gapTableName))

