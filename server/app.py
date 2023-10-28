import datetime
import math

import dicttoxml
import flask
import pandas as pd
from flask import Response, jsonify, request
from flask_cors import CORS, cross_origin
from sqlalchemy import create_engine
from sqlalchemy.pool import QueuePool

import GLOBAL_VARS
import nowcast_base

curr_utc_time_str = datetime.datetime.utcnow().strftime("%Y-%m-%d %H:%M:%S")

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


@app.route('/health-check', methods=['GET'])
def heath_check():
    return 'alive'


def pack_month_string(m):
    m_int = int(m)
    if m_int <= 9:
        return '0' + str(m_int)
    else:
        return str(m_int)


def get_quarter(val):
    QUARTER = {
        0: "Q1",
        0.25: "Q2",
        0.5: "Q3",
        0.75: "Q4"
    }
    return QUARTER[val % 1]


def get_year_and_quarter(val):
    return str(math.floor(val)) + get_quarter(val)


def fetch_data_frame_from_database(tableName, isGenericIndex=False):
    if isGenericIndex:
        df = pd.read_sql_table(table_name=tableName, con=engine, index_col='index')
    else:
        df = pd.read_sql_table(table_name=tableName, con=engine)
    return df


def fetch_processing_date_time(columnNames, tableName):
    table = fetch_data_frame_from_database(tableName, True)
    return table[columnNames[0]].iloc[0]


def fetch_recession_data(table=GLOBAL_VARS.recessions_table_name):
    table = fetch_data_frame_from_database(table, True)
    d = []
    for idx, row in table.iterrows():
        r = map(lambda x: str(int(x[:4]) + int(x[5:7]) / 12) if x != 'None' else x, row.values)
        d.append(dict(zip(GLOBAL_VARS.recs_df_column_names, r)))
    return d


def fetch_data_as_text(columnNames, tableName, latestRunUTC, isGenericIndex=False):
    ret = ''
    table = fetch_data_frame_from_database(tableName, isGenericIndex)
    for index, row in table.iterrows():
        ret += ','.join(map(str, row.values)) + '<br>'
    return '<html><body>' + ','.join(
        columnNames) + " || Latest Run (UTC): " + str(latestRunUTC) + " " + '<br>' + ret + '</html></body>'


def fetch_data_as_dict(columnNames, tableName, isGenericIndex=False):
    table = fetch_data_frame_from_database(tableName, isGenericIndex)
    d = dict()
    for idx, row in table.iterrows():
        r = list(map(str, row.values))
        d[r[0]] = dict(zip(columnNames[1:], r[1:]))

    return d


def fetch_data_as_csv(fileName, tableName, isGenericIndex=False):
    return Response(fetch_data_frame_from_database(tableName, isGenericIndex).
                    to_csv(index=False, header=False),
                    mimetype="text/csv",
                    headers={"Content-disposition":
                                 "attachment; filename=" + fileName + ".csv"})


def fetch_data(typeF, tableName, columnNames, fileName, singletonTableName):
    if typeF != 'csv':
        latest_run_utc = fetch_processing_date_time(GLOBAL_VARS.latest_update_df_column_names, singletonTableName)
        if typeF in ['json', 'xml', False]:
            if tableName == GLOBAL_VARS.gap_table_name:
                obs_dict = fetch_data_as_dict(columnNames, tableName)
                dict_to_list = sorted(list(obs_dict.items()), key=lambda k: k[0])
                concrete_obs = dict(dict_to_list[:-GLOBAL_VARS.number_of_nowcast_and_forecast_values])
                nowcast_forecast_obs = dict(dict_to_list[-GLOBAL_VARS.number_of_nowcast_and_forecast_values:])
                d = {'latestRunUTC': latest_run_utc,
                     'concreteObservations': concrete_obs,
                     'nowcastForecastObservations': nowcast_forecast_obs
                     }
            else:
                d = {'latestRunUTC': latest_run_utc,
                     'observations': fetch_data_as_dict(columnNames, tableName)}

            if typeF == 'json':
                return jsonify(d)
            elif typeF == 'xml':
                return dicttoxml.dicttoxml(d)
            else:  # just return dictionary
                return d
        else:  # typeF == 'text'
            return fetch_data_as_text(columnNames, tableName, latest_run_utc)
    else:  # typeF == 'csv'
        return fetch_data_as_csv(fileName, tableName)


@app.route('/time-series-data/monthly/', methods=['GET'])
def serve_monthly_data():
    return fetch_data(typeF=request.args.get("type"),
                      tableName=GLOBAL_VARS.monthly_table_name,
                      columnNames=GLOBAL_VARS.m_df_column_names,
                      singletonTableName=GLOBAL_VARS.latest_data_update_singleton_table_name,
                      fileName="monthly_data")


@app.route('/time-series-data/monthly-spread/', methods=['GET'])
def serve_monthly_spread_data():
    return fetch_data(typeF=request.args.get("type"),
                      tableName=GLOBAL_VARS.monthly_spread_table_name,
                      columnNames=GLOBAL_VARS.m_s_df_column_names,
                      singletonTableName=GLOBAL_VARS.latest_data_update_singleton_table_name,
                      fileName="monthly_spread_data")


@app.route('/time-series-data/quarterly/', methods=['GET'])
@cross_origin()
def serve_quarterly_data():
    is_in_data_update_state = nowcast_base.is_in_data_update_state
    return fetch_data(typeF=request.args.get("type"),
                      tableName=GLOBAL_VARS.quarterly_table_name
                      if not is_in_data_update_state
                      else GLOBAL_VARS.temporary_quarterly_table_name,
                      columnNames=GLOBAL_VARS.q_df_column_names,
                      singletonTableName=GLOBAL_VARS.latest_data_update_singleton_table_name
                      if not is_in_data_update_state
                      else GLOBAL_VARS.temporary_latest_data_update_singleton_table_name,
                      fileName="quarterly_data")


@app.route('/time-series-data/gap/', methods=['GET'])
@cross_origin()
def serve_gap_data():
    return fetch_data(typeF=request.args.get("type"),
                      tableName=GLOBAL_VARS.gap_table_name,
                      columnNames=GLOBAL_VARS.gap_df_column_names,
                      singletonTableName=GLOBAL_VARS.latest_nowcast_update_singleton_table_name,
                      fileName="gap_data")


@app.route('/time-series-data/monthly-indicators-last-4-months/', methods=['GET'])
@cross_origin()
def serve_monthly_data_last4_months():
    is_in_nowcast_update_state = nowcast_base.is_in_nowcast_update_state
    return fetch_data(typeF=request.args.get("type"),
                      tableName=GLOBAL_VARS.last_4_months_disp_results_table_name
                      if not is_in_nowcast_update_state
                      else GLOBAL_VARS.temporary_last_4_months_disp_results_table_name,
                      columnNames=GLOBAL_VARS.last_4_months_disp_results_column_names,
                      singletonTableName=GLOBAL_VARS.latest_nowcast_update_singleton_table_name
                      if not is_in_nowcast_update_state
                      else GLOBAL_VARS.temporary_latest_nowcast_update_singleton_table_name,
                      fileName="monthly_indicators_last_4_months")


@app.route('/historical-data/gap/', methods=['GET'])
@cross_origin()
def serve_historical_gap_data():
    return fetch_data(typeF=request.args.get("type"),
                      tableName=GLOBAL_VARS.gap_historical_table_name,
                      columnNames=GLOBAL_VARS.gap_historical_df_column_names,
                      singletonTableName=GLOBAL_VARS.latest_historical_nowcast_singleton_table_name,
                      fileName="current_quarter_historical_nowcasts")


@app.route('/historical-data/available-quarters/', methods=['GET'])
@cross_origin()
def serve_historical_quarters_data():
    return fetch_data(typeF=request.args.get("type"),
                      tableName=GLOBAL_VARS.old_historical_quarters_table_name,
                      columnNames=["index"] + GLOBAL_VARS.old_historical_quarters_column_names,
                      singletonTableName=GLOBAL_VARS.latest_historical_nowcast_singleton_table_name,
                      fileName="historical_nowcasts_quarters")


@app.route('/historical-data/previous-quarters/', methods=['GET'])
@cross_origin()
def serve_previous_quarter_historical_data():
    return fetch_data(typeF=request.args.get("type"),
                      tableName=GLOBAL_VARS.gap_historical_table_name + str(request.args.get("yearquarter")),
                      columnNames=GLOBAL_VARS.gap_historical_df_column_names,
                      singletonTableName=GLOBAL_VARS.latest_historical_nowcast_singleton_table_name,
                      fileName="historical_nowcasts_" + get_year_and_quarter(float(request.args.get("yearquarter"))))


@app.route('/gap-all-data/', methods=['GET'])
@cross_origin()
def serve_gap_all():
    is_in_nowcast_update_state = nowcast_base.is_in_nowcast_update_state
    obsDict = fetch_data(False, GLOBAL_VARS.gap_table_name
    if not is_in_nowcast_update_state
    else GLOBAL_VARS.temporary_gap_table_name,
                         GLOBAL_VARS.gap_df_column_names, None,
                         GLOBAL_VARS.latest_nowcast_update_singleton_table_name
                         if not is_in_nowcast_update_state
                         else GLOBAL_VARS.temporary_latest_nowcast_update_singleton_table_name)

    return jsonify({'recessions': fetch_recession_data(
        GLOBAL_VARS.recessions_table_name
        if not is_in_nowcast_update_state
        else GLOBAL_VARS.temporary_recessions_table_name), **obsDict})
