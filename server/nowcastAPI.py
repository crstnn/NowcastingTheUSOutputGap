import flask
from flask import Response, jsonify, make_response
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
    # resp = make_response(pd.read_sql_table(table_name=tableName, con=GLOBAL_VARS.URI, index_col='obsIndex').to_csv(index = False, header = False))
    # resp.headers["Content-Disposition"] = "attachment; filename=export.csv"
    # resp.headers["Content-Type"] = "text/csv"
    # return resp

    return Response(pd.read_sql_table(table_name=tableName, con=GLOBAL_VARS.URI, index_col='obsIndex').to_csv(index = False, header = False),
       mimetype="text/csv",
       headers={"Content-disposition":
       "attachment; filename=" + fileName + ".csv"})


@app.route('/tabular-data/monthly', methods=['GET'])
def serveMontlyData():
    return fetchDataAsText(GLOBAL_VARS.MdfColumnNames, GLOBAL_VARS.monthlyDataTableName)


@app.route('/tabular-data/monthly/csv', methods=['GET'])
def serveMontlyDataCSV():
    return fetchDataAsCSV("monthly", GLOBAL_VARS.monthlyDataTableName)


@app.route('/tabular-data/monthly-spread', methods=['GET'])
def serveMontlySpreadData():
    return fetchDataAsText(GLOBAL_VARS.MSdfColumnNames, GLOBAL_VARS.monthlySpreadDataTableName)

@app.route('/tabular-data/monthly-spread/csv', methods=['GET'])
def serveMontlySpreadDataCSV():
    return fetchDataAsCSV("monthly_spread", GLOBAL_VARS.monthlySpreadDataTableName)


@app.route('/tabular-data/quarterly', methods=['GET'])
def serveQuarterlyData():
    return fetchDataAsText(GLOBAL_VARS.QdfColumnNames, GLOBAL_VARS.quarterlyDataTableName)

@app.route('/tabular-data/quarterly/csv', methods=['GET'])
def serveQuarterlyDataCSV():
    return fetchDataAsCSV("quarterly", GLOBAL_VARS.quarterlyDataTableName)


@app.route('/tabular-data/gap/json', methods=['GET'])
def serveGapDataJSON():
    return jsonify({'nowcast_run_UTC': '',
                        'observations': fetchDataAsJSON(GLOBAL_VARS.gapdfColumnNames, GLOBAL_VARS.gapTableName)
                        })


@app.route('/tabular-data/gap/text', methods=['GET'])
def serveGapDataText():
    return fetchDataAsText(GLOBAL_VARS.gapdfColumnNames, GLOBAL_VARS.gapTableName)


# @app.route('/gap/', methods=['GET'])
# def serveGapf():
#     filetype = Request.args["filetype"]
#     if filetype == 'json':
#         return jsonify({'nowcast_run_UTC': '',
#                             'observations': fetchDataAsJSON(GLOBAL_VARS.gapdfColumnNames, GLOBAL_VARS.gapTableName)
#                             })
#     return fetchDataAsText(GLOBAL_VARS.gapdfColumnNames, GLOBAL_VARS.gapTableName)
