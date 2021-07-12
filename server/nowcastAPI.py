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
    return '<html><body>' + ','.join(
        columnNames) + " || Latest Run (UTC): " + latestRunUTC + " " + '<br>' + ret + '</html></body>'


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


def fetchData2(typeF, text, dict=None, csv=None):
    if typeF == 'json' and dict is not None:
        return jsonify(dict)
    elif typeF == 'xml' and dict is not None:
        return dicttoxml.dicttoxml(dict)
    elif typeF == 'csv' and csv is not None:
        return csv
    else:  # typeF == 'text'
        return text


def fetchData(typeF, latestRunUTC, tableName, columnNames, fileName):
    if typeF in ['json', 'xml']:
        d = {'latest_run_UTC': latestRunUTC,
             'observations': fetchDataAsDict(columnNames, tableName)}
        if typeF == 'json':
            return jsonify(d)
        elif typeF == 'xml':
            return dicttoxml.dicttoxml(d)
    elif typeF == 'csv':
        return fetchDataAsCSV(fileName, tableName)
    else:  # typeF == 'text'
        return fetchDataAsText(columnNames, tableName, latestRunUTC)


@app.route('/time-series-data/monthly/', methods=['GET'])
def serveMontlyData():
    latestRunUTC = fetchProcessingDateTime(GLOBAL_VARS.LUDdfColumnNames,
                                           GLOBAL_VARS.latestDataUpdateSingletonTableName)
    return fetchData(typeF=request.args.get("type"),
                     latestRunUTC=latestRunUTC,
                     tableName=GLOBAL_VARS.monthlyDataTableName,
                     columnNames=GLOBAL_VARS.MdfColumnNames,
                     fileName="monthly")


@app.route('/time-series-data/monthly-spread/', methods=['GET'])
def serveMontlySpreadData():
    latestRunUTC = fetchProcessingDateTime(GLOBAL_VARS.LUDdfColumnNames,
                                           GLOBAL_VARS.latestDataUpdateSingletonTableName)
    return fetchData(typeF=request.args.get("type"),
                     latestRunUTC=latestRunUTC,
                     tableName=GLOBAL_VARS.monthlySpreadDataTableName,
                     columnNames=GLOBAL_VARS.MSdfColumnNames,
                     fileName="monthly_spread")


@app.route('/time-series-data/quarterly/', methods=['GET'])
def serveQuarterlyData():
    latestRunUTC = fetchProcessingDateTime(GLOBAL_VARS.LUDdfColumnNames,
                                           GLOBAL_VARS.latestDataUpdateSingletonTableName)
    return fetchData(typeF=request.args.get("type"),
                     latestRunUTC=latestRunUTC,
                     tableName=GLOBAL_VARS.quarterlyDataTableName,
                     columnNames=GLOBAL_VARS.QdfColumnNames,
                     fileName="monthly_spread")


@app.route('/time-series-data/gap/', methods=['GET'])
def serveGapData():
    latestRunUTC = fetchProcessingDateTime(GLOBAL_VARS.LUNdfColumnNames,
                                           GLOBAL_VARS.latestNowcasterUpdateSingletonTableName)
    return fetchData(typeF=request.args.get("type"),
                     latestRunUTC=latestRunUTC,
                     tableName=GLOBAL_VARS.gapTableName,
                     columnNames=GLOBAL_VARS.gapdfColumnNames,
                     fileName="monthly_spread")
