import flask
from flask import Response, jsonify, request
from flask_cors import CORS, cross_origin
from sqlalchemy.pool import QueuePool
import GLOBAL_VARS
import pandas as pd
from sqlalchemy import create_engine
import dicttoxml
import datetime
import nowcastBase

currUTCTimeStr = datetime.datetime.utcnow().strftime("%Y-%m-%d %H:%M:%S")

app = flask.Flask(__name__)
cors = CORS(app)
app.config['CORS_HEADERS'] = 'Content-Type'

engine = create_engine(GLOBAL_VARS.URI,
                       echo=False,
                       pool_size=2,
                       max_overflow=1,
                       pool_use_lifo=False,
                       pool_pre_ping=True,
                       poolclass=QueuePool)


@app.route('/test', methods=['GET'])
def test():
    return 'test'


def packMonthString(m):
    m_int = int(m)
    if m_int <= 9:
        return '0' + str(m_int)
    else:
        return str(m_int)


def calculateDate(idx, isQuarterly):
    monthDivisor = 4 if isQuarterly else 12
    toQuarter = {
        1: 1,
        2: 4,
        3: 7,
        4: 10
    }
    if isQuarterly:
        return str(int(GLOBAL_VARS.ESTIMATION_ANCHOR_YEAR) + (idx // monthDivisor)) + '-' + str(
            packMonthString(toQuarter[((idx % monthDivisor) + 1)]))
    else:
        return str(int(GLOBAL_VARS.ESTIMATION_ANCHOR_YEAR) + (idx // monthDivisor)) + '-' + str(
            packMonthString((idx % monthDivisor) + 1))


def isShiftADisplayQuarterForward(quarter):
    d = {
        ".0": ['01', '02', '03'],
        ".25": ['04', '05', '06'],
        ".5": ['07', '08', '09'],
        ".75": ['10', '11', '12'],
    }
    return not currUTCTimeStr[5:7] in d[quarter]


def fetchDataFrameFromDatabase(tableName, isGenericIndex=False):
    if isGenericIndex:
        df = pd.read_sql_table(table_name=tableName, con=engine, index_col='index')
    else:
        df = pd.read_sql_table(table_name=tableName, con=engine)
    return df


def fetchProcessingDateTime(columnNames, tableName):
    table = fetchDataFrameFromDatabase(tableName, True)
    return table[columnNames[0]].iloc[0]


def fetchRecessionData(table=GLOBAL_VARS.recessionsDataTableName):
    table = fetchDataFrameFromDatabase(table, True)
    d = []
    for idx, row in table.iterrows():
        r = map(lambda x: str(int(x[:4]) + int(x[5:7]) / 12) if x != 'None' else x, row.values)
        d.append(dict(zip(GLOBAL_VARS.RECSdfColumnNames, r)))
    return d


def fetchDataAsText(columnNames, tableName, latestRunUTC, isGenericIndex=False):
    ret = ''
    table = fetchDataFrameFromDatabase(tableName, isGenericIndex)
    for index, row in table.iterrows():
        ret += ','.join(map(str, row.values)) + '<br>'
    return '<html><body>' + ','.join(
        columnNames) + " || Latest Run (UTC): " + latestRunUTC + " " + '<br>' + ret + '</html></body>'


def fetchDataAsDict(columnNames, tableName, isGenericIndex=False):
    table = fetchDataFrameFromDatabase(tableName, isGenericIndex)
    d = dict()
    for idx, row in table.iterrows():
        r = list(map(str, row.values))
        d[r[0]] = dict(zip(columnNames[1:], r[1:]))

    return d


def fetchDataAsCSV(fileName, tableName, isGenericIndex=False):
    return Response(fetchDataFrameFromDatabase(tableName, isGenericIndex).
                    to_csv(index=False, header=False),
                    mimetype="text/csv",
                    headers={"Content-disposition":
                                 "attachment; filename=" + fileName + ".csv"})


def fetchData(typeF, tableName, columnNames, fileName, singletonTableName):
    if typeF != 'csv':
        latestRunUTC = fetchProcessingDateTime(GLOBAL_VARS.latestUpdatedfColumnNames, singletonTableName)
        if typeF in ['json', 'xml', False]:
            if tableName == GLOBAL_VARS.gapTableName:
                obsDict = fetchDataAsDict(columnNames, tableName)
                dictToList = sorted(list(obsDict.items()), key=lambda k: k[0])
                concreteObs = dict(dictToList[:-GLOBAL_VARS.numberOfNowcastedAndForecastedValues])
                nowcastForecastObs = dict(dictToList[-GLOBAL_VARS.numberOfNowcastedAndForecastedValues:])
                d = {'latestRunUTC': latestRunUTC,
                     'concreteObservations': concreteObs,
                     'nowcastForecastObservations': nowcastForecastObs
                     }
            else:
                d = {'latestRunUTC': latestRunUTC,
                     'observations': fetchDataAsDict(columnNames, tableName)}

            if typeF == 'json':
                return jsonify(d)
            elif typeF == 'xml':
                return dicttoxml.dicttoxml(d)
            else:  # just return dictionary
                return d
        else:  # typeF == 'text'
            return fetchDataAsText(columnNames, tableName, latestRunUTC)
    else:  # typeF == 'csv'
        return fetchDataAsCSV(fileName, tableName)


@app.route('/time-series-data/monthly/', methods=['GET'])
def serveMontlyData():
    return fetchData(typeF=request.args.get("type"),
                     tableName=GLOBAL_VARS.monthlyDataTableName,
                     columnNames=GLOBAL_VARS.MdfColumnNames,
                     singletonTableName=GLOBAL_VARS.latestDataUpdateSingletonTableName,
                     fileName="monthly_data")


@app.route('/time-series-data/monthly-spread/', methods=['GET'])
def serveMontlySpreadData():
    return fetchData(typeF=request.args.get("type"),
                     tableName=GLOBAL_VARS.monthlySpreadDataTableName,
                     columnNames=GLOBAL_VARS.MSdfColumnNames,
                     singletonTableName=GLOBAL_VARS.latestDataUpdateSingletonTableName,
                     fileName="monthly_spread_data")


@app.route('/time-series-data/quarterly/', methods=['GET'])
@cross_origin()
def serveQuarterlyData():
    isInDataUpdateState = nowcastBase.isInDataUpdateState
    return fetchData(typeF=request.args.get("type"),
                     tableName=GLOBAL_VARS.quarterlyDataTableName
                     if not isInDataUpdateState
                     else GLOBAL_VARS.TEMPORARYquarterlyDataTableName,
                     columnNames=GLOBAL_VARS.QdfColumnNames,
                     singletonTableName=GLOBAL_VARS.latestDataUpdateSingletonTableName
                     if not isInDataUpdateState
                     else GLOBAL_VARS.TEMPORARYlatestDataUpdateSingletonTableName,
                     fileName="quarterly_data")


@app.route('/time-series-data/gap/', methods=['GET'])
@cross_origin()
def serveGapData():
    return fetchData(typeF=request.args.get("type"),
                     tableName=GLOBAL_VARS.gapTableName,
                     columnNames=GLOBAL_VARS.gapdfColumnNames,
                     singletonTableName=GLOBAL_VARS.latestNowcasterUpdateSingletonTableName,
                     fileName="gap_data")


@app.route('/time-series-data/monthly-indicators-last-4-months/', methods=['GET'])
@cross_origin()
def serveMontlyDataLast4Months():
    isInNowcastUpdateState = nowcastBase.isInNowcastUpdateState
    return fetchData(typeF=request.args.get("type"),
                     tableName=GLOBAL_VARS.last4MonthsDispResultsTableName
                     if not isInNowcastUpdateState
                     else GLOBAL_VARS.TEMPORARYlast4MonthsDispResultsTableName,
                     columnNames=GLOBAL_VARS.last4MonthsDispResultsColumnNames,
                     singletonTableName=GLOBAL_VARS.latestNowcasterUpdateSingletonTableName
                     if not isInNowcastUpdateState
                     else GLOBAL_VARS.TEMPORARYlatestNowcasterUpdateSingletonTableName,
                     fileName="monthly_indicators_last_4_months")


@app.route('/historical-data/gap/', methods=['GET'])
@cross_origin()
def serveHistoricalGapData():
    return fetchData(typeF=request.args.get("type"),
                     tableName=GLOBAL_VARS.gapHistoricalDataTableName,
                     columnNames=GLOBAL_VARS.gapHistoricaldfColumnNames,
                     singletonTableName=GLOBAL_VARS.latestHistoricalNowcastsSingletonTableName,
                     fileName="historical_nowcasts")


@app.route('/historical-data/available-quarters/', methods=['GET'])
@cross_origin()
def serveHistoricalQuartersData():
    if typeF != 'csv':
        latestRunUTC = fetchProcessingDateTime(GLOBAL_VARS.latestUpdatedfColumnNames, singletonTableName)
        if typeF in ['json', 'xml', False]:
            d = {'latestRunUTC': latestRunUTC,
                 'observations': fetchDataAsDict(columnNames, tableName)}

            if typeF == 'json':
                return jsonify(d)
            elif typeF == 'xml':
                return dicttoxml.dicttoxml(d)
            else:  # just return dictionary
                return d
        else:  # typeF == 'text'
            return fetchDataAsText(columnNames, tableName, latestRunUTC)
    else:  # typeF == 'csv'
        return fetchDataAsCSV(fileName, tableName)

    return fetchData(typeF=request.args.get("type"),
                     tableName=GLOBAL_VARS.oldHistoricalQuartersDataTableName,
                     columnNames=GLOBAL_VARS.oldHistoricalQuartersDataColumnNames,
                     singletonTableName=GLOBAL_VARS.latestHistoricalNowcastsSingletonTableName,
                     fileName="historical_nowcasts_quarters")


@app.route('/historical-data/previous-quarters/', methods=['GET'])
@cross_origin()
def servePreviousQuarterHistoricalData():
    return fetchData(typeF=request.args.get("type"),
                     tableName=GLOBAL_VARS.gapHistoricalDataTableName + str(request.args.get("yearquarter")),
                     columnNames=GLOBAL_VARS.gapHistoricaldfColumnNames,
                     singletonTableName=GLOBAL_VARS.latestHistoricalNowcastsSingletonTableName,
                     fileName="historical_nowcasts_" + str(request.args.get("yearquarter")) + "_yearquarter")


@app.route('/gap-all-data/', methods=['GET'])
@cross_origin()
def serveGapAll():
    isInNowcastUpdateState = nowcastBase.isInNowcastUpdateState
    obsDict = fetchData(False, GLOBAL_VARS.gapTableName
    if not isInNowcastUpdateState
    else GLOBAL_VARS.TEMPORARYgapTableName,
                        GLOBAL_VARS.gapdfColumnNames, None,
                        GLOBAL_VARS.latestNowcasterUpdateSingletonTableName
                        if not isInNowcastUpdateState
                        else GLOBAL_VARS.TEMPORARYlatestNowcasterUpdateSingletonTableName)

    return jsonify({'recessions': fetchRecessionData(
        GLOBAL_VARS.recessionsDataTableName
        if not isInNowcastUpdateState
        else GLOBAL_VARS.TEMPORARYrecessionsDataTableName), **obsDict})
