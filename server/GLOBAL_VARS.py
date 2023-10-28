URI = 'REMOVED'
FRED_API_KEY = 'REMOVED'
QUANDL_API_KEY = 'REMOVED'
monthly_table_name = 'monthlyData'
monthly_spread_table_name = 'monthlySpreadData'
quarterly_table_name = 'quarterlyData'
last_4_months_disp_results_table_name = 'monthlyToDispDataLast4'
latest_nowcast_update_singleton_table_name = 'latestNowcasterUpdate'
temporary_latest_data_update_singleton_table_name = 'temporaryLatestDataUpdate'
temporary_last_4_months_disp_results_table_name = 'temporaryMonthlyToDispDataLast4'
temporary_latest_nowcast_update_singleton_table_name = 'temporaryLatestNowcasterUpdate'
temporary_latest_historic_nowcast_singleton_table_name = 'temporaryLatestHistoricNowcastsUpdate'
temporary_recessions_table_name = "temporaryRecessionsData"
temporary_quarterly_table_name = 'temporaryQuarterlyData'
temporary_gap_table_name = 'temporaryGap'
temporary_gap_historical_data_table_name = 'temporaryHistoricalGap'
latest_data_update_singleton_table_name = 'latestDataUpdate'
latest_historical_nowcast_singleton_table_name = 'latestHistoricalNowcastsUpdate'
recessions_table_name = "recessionsData"
gap_table_name = 'gap'
gap_historical_table_name = 'historicalGap'  # latest gap wont have a quarter suffix
old_historical_quarters_table_name = 'historicalNowcastQuarters'
old_historical_quarters_column_names = ["date"]
m_df_column_names = ["date", "FEDFUNDS", "UMCSENT", "U2RATE", "CPIAUCSL", "INDPRO", "HOUST", "SP500"]
m_s_df_column_names = ["date", "BAA", "AAA", "DGS10", "DGS1"]
q_df_column_names = ["date", "GDPC1"]
gap_df_column_names = ["date", "gapPercentage", "isRealized"]
latest_update_df_column_names = ["latestRunUTCDateTime"]
recs_df_column_names = ["peakDate", "troughDate"]
last_4_months_disp_results_column_names = ["date", "FEDFUNDS", "TERMSPREAD", "RISKSPREAD", "SP500PERC", "UMCSENT",
                                           "U2RATE", "CPIAUCSLPERC", "INDPROPERC", "HOUSTPERC"]
gap_historical_df_column_names = ["date", "gapPercentage"]

OBSERVATION_START = "1967-01-01"

ESTIMATION_ANCHOR_YEAR = 1967.25  # the decimal is only the anchor for the estimates

number_of_nowcast_and_forecast_values = 6
