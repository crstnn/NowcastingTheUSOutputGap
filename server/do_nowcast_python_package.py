import datetime

import matlab
import nowcaster
import pandas as pd
from sqlalchemy import create_engine

import GLOBAL_VARS
import nowcast_base
import populate_database


def do_nowcast():
    populate_database.scrape_data()

    nowcast_base.is_in_nowcast_update_state = True

    curr_utc_time_str = datetime.datetime.utcnow().strftime("%Y-%m-%d %H:%M:%S")

    engine = create_engine(
        GLOBAL_VARS.URI,
        echo=False)

    monthly_df = pd.read_sql(GLOBAL_VARS.monthly_table_name, con=engine, index_col='date',
                             coerce_float=True).replace('', float('nan')). \
        replace('#NA', float('nan')).dropna(how='all')
    monthly_spread_df = pd.read_sql(GLOBAL_VARS.monthly_spread_table_name, con=engine, index_col='date',
                                    coerce_float=True).replace('', float('nan')). \
        replace('#NA', float('nan')).dropna(how='all')
    quarterly_spread_df = pd.read_sql(GLOBAL_VARS.quarterly_table_name, con=engine, index_col='date',
                                      coerce_float=True).replace('', float('nan')). \
        replace('#NA', float('nan')).dropna(how='all')

    engine.dispose()

    monthly_args = []
    monthly_spread_args = []
    quarterly_args = []

    def pre_proc_nan(a):
        for idx in range(len(a)):
            if a[idx] == "#NA" or a[idx] == "":
                a[idx] = float("nan")
            elif not isinstance(a[idx], float):
                a[idx] = float(a[idx])
        return a

    for col in GLOBAL_VARS.m_df_column_names[1:]:
        monthly_column = pre_proc_nan(monthly_df[col].tolist())
        monthly_args.append(matlab.double(monthly_column, size=(len(monthly_column), 1)))

    for col in GLOBAL_VARS.m_s_df_column_names[1:]:
        monthly_spread_column = pre_proc_nan(monthly_spread_df[col].tolist())
        monthly_spread_args.append(matlab.double(monthly_spread_column, size=(len(monthly_spread_column), 1)))

    for col in GLOBAL_VARS.q_df_column_names[1:]:
        quarterly_column = pre_proc_nan(quarterly_spread_df[col].tolist())
        quarterly_args.append(matlab.double(quarterly_column, size=(len(quarterly_column), 1)))

    nowcast_alg = nowcaster.initialize()

    output_args = nowcast_alg.gap_calc(*(quarterly_args + monthly_args + monthly_spread_args))

    nowcast_alg.terminate()

    gap_df = pd.DataFrame(columns=GLOBAL_VARS.gap_df_column_names)

    year_quarter = GLOBAL_VARS.ESTIMATION_ANCHOR_YEAR
    for obs_idx in range(len(output_args)):
        row_entry = pd.Series([year_quarter, *output_args[obs_idx], obs_idx < len(quarterly_column) - 1],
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

    gap_df.to_sql(GLOBAL_VARS.temporary_gap_table_name, con=engine, if_exists='replace')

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
    do_nowcast()
