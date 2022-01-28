URI = 'REMOVED'
FRED_API_KEY = 'REMOVED'
QUANDL_API_KEY = 'REMOVED'
monthlyDataTableName = 'monthlyData'
monthlySpreadDataTableName = 'monthlySpreadData'
quarterlyDataTableName = 'quarterlyData'
last4MonthsDispResultsTableName = 'monthlyToDispDataLast4'
latestNowcasterUpdateSingletonTableName = 'latestNowcasterUpdate'
TEMPORARYlatestDataUpdateSingletonTableName = 'temporaryLatestDataUpdate'
TEMPORARYlast4MonthsDispResultsTableName = 'temporaryMonthlyToDispDataLast4'
TEMPORARYlatestNowcasterUpdateSingletonTableName = 'temporaryLatestNowcasterUpdate'
TEMPORARYlatestHistoricNowcastsSingletonTableName = 'temporaryLatestHistoricNowcastsUpdate'
TEMPORARYrecessionsDataTableName = "temporaryRecessionsData"
TEMPORARYquarterlyDataTableName = 'temporaryQuarterlyData'
TEMPORARYgapTableName = 'temporaryGap'
TEMPORARYgapHistoricalDataTableName = 'temporaryHistoricalGap'
latestDataUpdateSingletonTableName = 'latestDataUpdate'
latestHistoricalNowcastsSingletonTableName = 'latestHistoricalNowcastsUpdate'
recessionsDataTableName = "recessionsData"
gapTableName = 'gap'
gapHistoricalDataTableName = 'historicalGap'  # latest gap wont have a quarter suffix
oldHistoricalQuartersDataTableName = 'historicalNowcastQuarters'
oldHistoricalQuartersDataColumnNames = ["index", "date"]
MdfColumnNames = ["date", "FEDFUNDS", "UMCSENT", "U2RATE", "CPIAUCSL", "INDPRO", "HOUST", "SP500"]
MSdfColumnNames = ["date", "BAA", "AAA", "DGS10", "DGS1"]
QdfColumnNames = ["date", "GDPC1"]
gapdfColumnNames = ["date", "gapPercentage", "isRealized"]
latestUpdatedfColumnNames = ["latestRunUTCDateTime"]
RECSdfColumnNames = ["peakDate", "troughDate"]
last4MonthsDispResultsColumnNames = ["date", "FEDFUNDS", "TERMSPREAD", "RISKSPREAD", "SP500PERC", "UMCSENT", "U2RATE",
                                     "CPIAUCSLPERC", "INDPROPERC", "HOUSTPERC"]
gapHistoricaldfColumnNames = ["date", "gapPercentage"]

OBSERVATION_START = "1967-01-01"

ESTIMATION_ANCHOR_YEAR = 1967.25  # the decimal is only the anchor for the estimates

numberOfNowcastedAndForecastedValues = 6
