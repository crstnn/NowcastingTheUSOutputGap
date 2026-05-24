import numpy as np
import pandas as pd

import GLOBAL_VARS
from utils import convert_to_year_quarter


def update_singleton_update_time(engine, curr_utc_time_str,
                                 table_name=GLOBAL_VARS.latest_nowcast_update_singleton_table_name):
    last_updated_df = pd.DataFrame([curr_utc_time_str], columns=GLOBAL_VARS.latest_update_df_column_names)
    last_updated_df.to_sql(table_name, con=engine, if_exists='replace', index_label='index')


def update_last_4_months_results(engine, Mdf, MSdf, table_name=GLOBAL_VARS.last_4_months_disp_results_table_name):
    last_4_months_disp_results_df = pd.DataFrame(columns=GLOBAL_VARS.last_4_months_disp_results_column_names).set_index(
        GLOBAL_VARS.DATE_INDEX)

    last_4_months_disp_results_df["FEDFUNDS"] = Mdf["FEDFUNDS"].iloc[-4:]
    last_4_months_disp_results_df["TERMSPREAD"] = pd.to_numeric(MSdf["DGS10"].iloc[-4:]) - pd.to_numeric(
        MSdf["DGS1"].iloc[-4:])
    last_4_months_disp_results_df["RISKSPREAD"] = pd.to_numeric(MSdf["BAA"].iloc[-4:]) - pd.to_numeric(
        MSdf["AAA"].iloc[-4:])
    last_4_months_disp_results_df["UMCSENT"] = Mdf["UMCSENT"].iloc[-4:]
    last_4_months_disp_results_df["U2RATE"] = Mdf["U2RATE"].iloc[-4:]
    last_4_months_disp_results_df["CPIAUCSLPERC"] = (
            pd.to_numeric(Mdf["CPIAUCSL"].iloc[-5:]).pct_change(fill_method=None).iloc[-4:] * 100)
    last_4_months_disp_results_df["INDPROPERC"] = (
            pd.to_numeric(Mdf["INDPRO"].iloc[-5:]).pct_change(fill_method=None).iloc[-4:] * 100)
    last_4_months_disp_results_df["HOUSTPERC"] = (
            pd.to_numeric(Mdf["HOUST"].iloc[-5:]).pct_change(fill_method=None).iloc[-4:] * 100)
    last_4_months_disp_results_df["SP500PERC"] = (
            pd.to_numeric(Mdf["SP500"].iloc[-5:]).pct_change(fill_method=None).iloc[-4:] * 100)

    last_4_months_disp_results_df = last_4_months_disp_results_df.replace(np.NaN, "None")

    last_4_months_disp_results_df.to_sql(table_name, con=engine, if_exists='replace')


def update_historical_nowcast_results(engine, curr_utc_time_str, gap_df,
                                      table_name_prefix=GLOBAL_VARS.gap_historical_table_name_prefix,
                                      singleton_table_name=GLOBAL_VARS.latest_historical_nowcast_singleton_table_name):
    date_utc = curr_utc_time_str[:10]
    current_nowcast_period = gap_df.index[-GLOBAL_VARS.number_of_nowcast_and_forecast_values]
    current_nowcast_period_str = str(current_nowcast_period)

    # ensure the old historical quarters list table exists (only on initial setup)
    if not engine.has_table(GLOBAL_VARS.old_historical_quarters_table_name):
        pd.DataFrame(columns=GLOBAL_VARS.old_historical_quarters_column_names) \
            .to_sql(con=engine, name=GLOBAL_VARS.old_historical_quarters_table_name,
                    if_exists='fail')

    # Always ensure the current quarter-specific table name is recorded in the historical quarters list.
    # Each quarter gets its own table named <table_name_prefix><quarter>.
    new_table_name = table_name_prefix + str(current_nowcast_period)

    # Ensure the new quarter table name is listed in the old_historical_quarters table
    historical_quarters_df = pd.read_sql(GLOBAL_VARS.old_historical_quarters_table_name, index_col='index',
                                         con=engine)
    # add the new table name if not already present
    if new_table_name and new_table_name not in historical_quarters_df.values:
        next_index = (historical_quarters_df.index.max() + 1) if not historical_quarters_df.empty else 0
        historical_quarters_df.loc[next_index] = (
            dict(zip(GLOBAL_VARS.old_historical_quarters_column_names, [new_table_name]))
        )
        historical_quarters_df.to_sql(GLOBAL_VARS.old_historical_quarters_table_name, con=engine,
                                      if_exists='replace')

    # Target table for the current quarter (each quarter has its own table)
    target_table_name = table_name_prefix + current_nowcast_period_str

    # Read existing quarter table if present, otherwise create an empty one
    if engine.has_table(target_table_name):
        historical_nowcasts_df = pd.read_sql(target_table_name, con=engine, index_col=GLOBAL_VARS.DATE_INDEX,
                                             coerce_float=True)
    else:
        historical_nowcasts_df = pd.DataFrame(columns=GLOBAL_VARS.gap_historical_df_column_names).set_index(
            GLOBAL_VARS.DATE_INDEX)

    # append/update today's row
    historical_nowcasts_df.loc[date_utc] = [
        gap_df[GLOBAL_VARS.gap_df_column_names[1]][gap_df.index[-GLOBAL_VARS.number_of_nowcast_and_forecast_values]],
        convert_to_year_quarter(current_nowcast_period)
    ]

    # write back the quarter-specific table
    historical_nowcasts_df.to_sql(target_table_name, con=engine, if_exists='replace')

    # update singleton to the current period
    update_singleton_update_time(engine, current_nowcast_period_str, singleton_table_name)
