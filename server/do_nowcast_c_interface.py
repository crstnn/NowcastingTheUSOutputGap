import ctypes
import datetime
import os

import pandas as pd
from sqlalchemy import create_engine

import GLOBAL_VARS
import nowcast_base
import populate_database


class DataStruct(ctypes.Structure):
    _fields_ = [
        ('data', ctypes.POINTER(ctypes.c_double)),
        ('size', ctypes.POINTER(ctypes.c_int)),
        ('allocatedSize', ctypes.c_int),
        ('numDimensions', ctypes.c_int),
        ('canFreeData', ctypes.c_bool)
    ]


def create_EMX_array(arr):
    rows = len(arr)
    numEl = rows

    array = (ctypes.c_double * len(arr))(*arr)

    size_list = [rows]
    size = (ctypes.c_int * len(size_list))(*size_list)

    allocatedSize = numEl
    numDimensions = 1
    canFreeData = True
    return ctypes.pointer(DataStruct(array, size, allocatedSize, numDimensions, canFreeData))


def create_Empty_EMX_array():
    array = ctypes.POINTER(ctypes.c_double)()

    size_list = [0]
    size = (ctypes.c_int * len(size_list))(*size_list)

    allocatedSize = 0
    numDimensions = 1
    canFreeData = True
    return ctypes.pointer(DataStruct(array, size, allocatedSize, numDimensions, canFreeData))


def perform_nowcast():
    populate_database.scrape_data()

    nowcast_base.is_in_nowcast_update_state = True

    curr_utc_time_str = datetime.datetime.utcnow().strftime("%Y-%m-%d %H:%M:%S")

    engine = create_engine(
        GLOBAL_VARS.URI,
        echo=False)

    monthly_df = pd.read_sql(GLOBAL_VARS.monthly_table_name, con=engine, index_col='date',
                             coerce_float=True).replace('', float('nan')).replace('.', float('nan')) \
        .replace('#NA', float('nan')).dropna(how='all').astype(float)
    monthly_spread_df = pd.read_sql(GLOBAL_VARS.monthly_spread_table_name, con=engine, index_col='date',
                                    coerce_float=True).replace('', float('nan')).replace('.', float('nan')) \
        .replace('#NA', float('nan')).dropna(how='all').astype(float)
    quarterly_df = pd.read_sql(GLOBAL_VARS.quarterly_table_name, con=engine, index_col='date',
                               coerce_float=True).replace('', float('nan')).replace('.', float('nan')) \
        .replace('#NA', float('nan')).dropna(how='all').astype(float)

    engine.dispose()

    monthly_args = []
    monthly_spread_args = []
    quarterly_args = []

    for col in GLOBAL_VARS.m_df_column_names[1:]:
        monthly_column = monthly_df[col].to_list()
        monthly_args.append(create_EMX_array(monthly_column))

    for col in GLOBAL_VARS.m_s_df_column_names[1:]:
        monthly_spread_column = monthly_spread_df[col].to_list()
        monthly_spread_args.append(create_EMX_array(monthly_spread_column))

    for col in GLOBAL_VARS.q_df_column_names[1:]:
        quarterly_column = quarterly_df[col].to_list()
        quarterly_args.append(create_EMX_array(quarterly_column))

    if os.name == "nt":
        print("gap_calc.dll about to load")
        nowcast_alg = ctypes.cdll.LoadLibrary('./codegen/dll/gap_calc/gap_calc.dll').gap_calc
        print("gap_calc.dll loaded")
    elif os.name == "posix":
        print("gap_calc.so about to load")
        nowcast_alg = ctypes.cdll.LoadLibrary('./codegen/dll/gap_calc/gap_calc.so').gap_calc
        print("gap_calc.so loaded")
    else:
        raise OSError('Code invoked on the wrong operating system')

    nowcast_alg.argtypes = [ctypes.POINTER(DataStruct)] * 13
    nowcast_alg.restype = None

    inputArgs = quarterly_args + monthly_args + monthly_spread_args
    output_gap_result = create_Empty_EMX_array()

    print("initialising the nowcast model")
    nowcast_alg(*inputArgs, output_gap_result)
    print("nowcast model finished")

    gap_df = pd.DataFrame(columns=GLOBAL_VARS.gap_df_column_names)

    year_quarter = GLOBAL_VARS.ESTIMATION_ANCHOR_YEAR
    for obs_idx in range(getattr(output_gap_result.contents, "size")[0]):
        print(getattr(output_gap_result.contents, "data")[obs_idx])
        row_entry = pd.Series([year_quarter, getattr(output_gap_result.contents, "data")[obs_idx],
                               obs_idx < len(quarterly_column) - 1],
                              index=GLOBAL_VARS.gap_df_column_names)
        gap_df = gap_df.append(row_entry, ignore_index=True)
        year_quarter += 0.25

    engine = create_engine(
        GLOBAL_VARS.URI,
        echo=False)

    gap_df = gap_df.set_index('date')

    gap_df.to_sql(GLOBAL_VARS.gap_table_name, con=engine, if_exists='replace')

    nowcast_base.update_last_4_months_results(engine, monthly_df, monthly_spread_df)

    nowcast_base.update_singleton_update_time(engine, curr_utc_time_str,
                                              GLOBAL_VARS.latest_nowcast_update_singleton_table_name)

    nowcast_base.update_historical_nowcast_results(engine, curr_utc_time_str, gap_df)

    populate_database.write_recession_to_database(GLOBAL_VARS.recessions_table_name,
                                                  pd.DataFrame(columns=GLOBAL_VARS.recs_df_column_names), engine)

    nowcast_base.is_in_nowcast_update_state = False

    ########################### write to temporary table ###############################

    gap_df.to_sql(GLOBAL_VARS.temporary_gap_table_name, con=engine, if_exists='replace', index_label='obsIndex')

    nowcast_base.update_last_4_months_results(engine, monthly_df, monthly_spread_df,
                                              GLOBAL_VARS.temporary_last_4_months_disp_results_table_name)

    nowcast_base.update_singleton_update_time(engine, curr_utc_time_str,
                                              GLOBAL_VARS.temporary_latest_nowcast_update_singleton_table_name)

    nowcast_base.update_temporary_historical_nowcast_results(engine, curr_utc_time_str, gap_df,
                                                             GLOBAL_VARS.temporary_gap_historical_data_table_name,
                                                             GLOBAL_VARS.temporary_latest_historic_nowcast_singleton_table_name)

    populate_database.write_recession_to_database(GLOBAL_VARS.temporary_recessions_table_name,
                                                  pd.DataFrame(columns=GLOBAL_VARS.recs_df_column_names), engine)

    engine.dispose()

    ######################################################################################

    print("nowcast update successful")


if __name__ == "__main__":
    perform_nowcast()
