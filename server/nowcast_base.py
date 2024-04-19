import numpy as np
import pandas as pd

import GLOBAL_VARS

# @TODO: not used - need to combine schedule in boot of API endpoints
# bit flipped when nowcast is run and serves data from temporary table.
is_in_nowcast_update_state = False
is_in_data_update_state = False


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
                                      table_name=GLOBAL_VARS.gap_historical_table_name,
                                      singleton_table_name=GLOBAL_VARS.latest_historical_nowcast_singleton_table_name):
    date_utc = curr_utc_time_str[:10]
    current_nowcast_period = gap_df.index[-GLOBAL_VARS.number_of_nowcast_and_forecast_values]

    if engine.has_table(singleton_table_name):
        year_and_quarter_of_last_update_utc = float(pd.read_sql(singleton_table_name, con=engine,
                                                                index_col='index')[
                                                        GLOBAL_VARS.latest_update_df_column_names[0]].iloc[0])
    else:  # only necessary on setup
        year_and_quarter_of_last_update_utc = -1

    if not engine.has_table(GLOBAL_VARS.old_historical_quarters_table_name):  # only on initial setup
        pd.DataFrame(columns=GLOBAL_VARS.old_historical_quarters_column_names) \
            .to_sql(con=engine, name=GLOBAL_VARS.old_historical_quarters_table_name,
                    if_exists='replace')

    if not engine.has_table(table_name):  # only on initial setup
        # create empty table in DB
        pd.DataFrame(columns=GLOBAL_VARS.gap_historical_df_column_names).set_index(GLOBAL_VARS.DATE_INDEX) \
            .to_sql(con=engine, name=table_name, if_exists='replace', index_label='index')

    if current_nowcast_period > year_and_quarter_of_last_update_utc:  # isNewQuarter

        # create new table in the database for the previous quarter's historical nowcasts
        historical_nowcasts_df = pd.read_sql(table_name, con=engine, index_col=GLOBAL_VARS.DATE_INDEX,
                                             coerce_float=True)

        old_historic_nowcast_table_name = table_name + str(year_and_quarter_of_last_update_utc)

        historical_nowcasts_df.to_sql(old_historic_nowcast_table_name, con=engine, if_exists='replace')

        # create new historical nowcast date in list of old dates
        old_historical_quarters_df = pd.read_sql(GLOBAL_VARS.old_historical_quarters_table_name, index_col='index',
                                                 con=engine)

        old_historical_quarters_df = \
            old_historical_quarters_df.append(pd.Series([old_historic_nowcast_table_name],
                                                        index=GLOBAL_VARS.old_historical_quarters_column_names),
                                              ignore_index=True)

        old_historical_quarters_df.to_sql(GLOBAL_VARS.old_historical_quarters_table_name, con=engine,
                                          if_exists='replace')

        # empty latest historical nowcasts table
        pd.DataFrame(columns=GLOBAL_VARS.gap_historical_df_column_names).set_index(GLOBAL_VARS.DATE_INDEX) \
            .to_sql(con=engine, name=table_name, if_exists='replace')

    historical_nowcasts_df = pd.read_sql(table_name, con=engine, index_col=GLOBAL_VARS.DATE_INDEX,
                                         coerce_float=True)

    current_nowcast_period_str = str(current_nowcast_period)

    historical_nowcasts_df.loc[date_utc] = \
        [gap_df[GLOBAL_VARS.gap_df_column_names[1]][gap_df.index[-GLOBAL_VARS.number_of_nowcast_and_forecast_values]],
         current_nowcast_period_str]

    historical_nowcasts_df.to_sql(table_name, con=engine, if_exists='replace')

    update_singleton_update_time(engine, current_nowcast_period_str, singleton_table_name)


def update_temporary_historical_nowcast_results(engine, curr_utc_time_str, gap_df,
                                                table_name=GLOBAL_VARS.temporary_gap_historical_data_table_name,
                                                singleton_table_name=GLOBAL_VARS.temporary_latest_historic_nowcast_singleton_table_name):
    date_utc = curr_utc_time_str[:10]
    current_nowcast_period = gap_df.index[-GLOBAL_VARS.number_of_nowcast_and_forecast_values]

    if engine.has_table(singleton_table_name):
        year_and_quarter_of_last_update_utc = float(pd.read_sql(singleton_table_name, con=engine,
                                                                index_col='index')[
                                                        GLOBAL_VARS.latest_update_df_column_names[0]].iloc[0])
    else:  # only necessary on setup
        year_and_quarter_of_last_update_utc = -1

    if current_nowcast_period > year_and_quarter_of_last_update_utc or not engine.has_table(table_name):  # isNewQuarter

        # empty latest historical nowcast table
        pd.DataFrame(columns=GLOBAL_VARS.gap_historical_df_column_names).set_index(GLOBAL_VARS.DATE_INDEX) \
            .to_sql(con=engine, name=table_name, if_exists='replace')

    historical_nowcast_df = pd.read_sql(table_name, con=engine, index_col=GLOBAL_VARS.DATE_INDEX,
                                        coerce_float=True)

    current_nowcast_period_str = str(current_nowcast_period)

    historical_nowcast_df.loc[date_utc] = \
        [gap_df[GLOBAL_VARS.gap_df_column_names[1]][gap_df.index[-GLOBAL_VARS.number_of_nowcast_and_forecast_values]],
         current_nowcast_period_str]

    historical_nowcast_df.to_sql(table_name, con=engine, if_exists='replace')
