import flask
from flask import Response, jsonify, request
from flask_cors import CORS, cross_origin
from sqlalchemy.pool import NullPool
import GLOBAL_VARS
import pandas as pd
from sqlalchemy import create_engine
import dicttoxml

app = flask.Flask(__name__)
cors = CORS(app)
app.config['CORS_HEADERS'] = 'Content-Type'


@app.route('/test', methods=['GET'])
def test():
    return 'test'


def fetchDataFrameFromDatabase(tableName):
    engine = create_engine(GLOBAL_VARS.URI, echo=False, poolclass=NullPool)
    df = pd.read_sql_table(table_name=tableName, con=engine, index_col='obsIndex')
    engine.dispose()
    return df


def fetchProcessingDateTime(columnNames, tableName):
    table = fetchDataFrameFromDatabase(tableName)
    return table[columnNames[0]].iloc[0]


def fetchDataAsText(columnNames, tableName, latestRunUTC):
    ret = ''
    table = fetchDataFrameFromDatabase(tableName)
    for index, row in table.iterrows():
        ret += ','.join(map(str, row.values)) + '<br>'
    return '<html><body>' + ','.join(
        columnNames) + " || Latest Run (UTC): " + latestRunUTC + " " + '<br>' + ret + '</html></body>'


def fetchDataAsDict(columnNames, tableName, asString=True, isMonthly=True):
    table = fetchDataFrameFromDatabase(tableName)
    d = dict()
    anchorYear = 1967
    periodicity = 0.25 if isMonthly else 0.5
    for index, row in table.iterrows():
        if asString:
            r = map(str, row.values)
            d[str(index)] = dict(zip(columnNames, r))
        else:
            r = map(float, row.values)
            d[anchorYear] = dict(zip(columnNames, r))
            anchorYear += periodicity
    return d


def fetchDataAsCSV(fileName, tableName):
    return Response(fetchDataFrameFromDatabase(tableName).
                    to_csv(index=False, header=False),
                    mimetype="text/csv",
                    headers={"Content-disposition":
                                 "attachment; filename=" + fileName + ".csv"})


def fetchData(typeF, tableName, columnNames, fileName, singletonTableName, singletonTableColumnNames):
    if typeF != 'csv':
        latestRunUTC = fetchProcessingDateTime(singletonTableColumnNames, singletonTableName)
        if typeF in ['json', 'xml']:
            if tableName == GLOBAL_VARS.gapTableName:
                obsDict = fetchDataAsDict(columnNames, tableName, False)
                dictToList = sorted(list(obsDict.items()), key=lambda k: k[0])
                print(dictToList)
                concreteObs = dict(dictToList[:-6])
                nowcastForecastObs = dict(dictToList[-6:])
                d = {'latestRunUTC': latestRunUTC,
                     'concreteObservations': concreteObs,
                     'nowcastForecastObservations': nowcastForecastObs
                     }
            else:
                d = {'latestRunUTC': latestRunUTC,
                     'observations': fetchDataAsDict(columnNames, tableName, True)}

            if typeF == 'json':
                return jsonify(d)
            elif typeF == 'xml':
                return dicttoxml.dicttoxml(d)
        else:  # typeF == 'text'
            return fetchDataAsText(columnNames, tableName, latestRunUTC)
    else:  # typeF == 'csv'
        return fetchDataAsCSV(fileName, tableName)


@app.route('/time-series-data/monthly/', methods=['GET'])
def serveMontlyData():
    return fetchData(typeF=request.args.get("type"),
                     tableName=GLOBAL_VARS.monthlyDataTableName,
                     columnNames=GLOBAL_VARS.MdfColumnNames,
                     singletonTableColumnNames=GLOBAL_VARS.LUDdfColumnNames,
                     singletonTableName=GLOBAL_VARS.latestDataUpdateSingletonTableName,
                     fileName="monthly")


@app.route('/time-series-data/monthly-spread/', methods=['GET'])
def serveMontlySpreadData():
    return fetchData(typeF=request.args.get("type"),
                     tableName=GLOBAL_VARS.monthlySpreadDataTableName,
                     columnNames=GLOBAL_VARS.MSdfColumnNames,
                     singletonTableColumnNames=GLOBAL_VARS.LUDdfColumnNames,
                     singletonTableName=GLOBAL_VARS.latestDataUpdateSingletonTableName,
                     fileName="monthly_spread")


@app.route('/time-series-data/quarterly/', methods=['GET'])
def serveQuarterlyData():
    return fetchData(typeF=request.args.get("type"),
                     tableName=GLOBAL_VARS.quarterlyDataTableName,
                     columnNames=GLOBAL_VARS.QdfColumnNames,
                     singletonTableColumnNames=GLOBAL_VARS.LUDdfColumnNames,
                     singletonTableName=GLOBAL_VARS.latestDataUpdateSingletonTableName,
                     fileName="quarterly")


@app.route('/time-series-data/gap/', methods=['GET'])
@cross_origin()
def serveGapData():
    return fetchData(typeF=request.args.get("type"),
                     tableName=GLOBAL_VARS.gapTableName,
                     columnNames=GLOBAL_VARS.gapdfColumnNames,
                     singletonTableColumnNames=GLOBAL_VARS.LUNdfColumnNames,
                     singletonTableName=GLOBAL_VARS.latestNowcasterUpdateSingletonTableName,
                     fileName="gap")
