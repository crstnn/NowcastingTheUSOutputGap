URI = 'REMOVED'
FRED_API_KEY = 'REMOVED'
QUANDL_API_KEY = 'REMOVED'
monthlyDataTableName = 'monthlyData'
monthlySpreadDataTableName = 'monthlySpreadData'
quarterlyDataTableName = 'quarterlyData'
last5MonthsMonthlyResultsTableName = 'monthlyDataLast5'
latestDataUpdateSingletonTableName = 'latestDataUpdate'
latestNowcasterUpdateSingletonTableName = 'latestNowcasterUpdate'
gapTableName = 'gap'
MdfColumnNames = ["FEDFUNDS", "UMCSENT", "UNRATE", "CPIAUCSL", "INDPRO", "HOUST", "SP500"]
MSdfColumnNames = ["BAA", "AAA", "DGS10", "DGS1"]
QdfColumnNames = ["GDPC1"]
gapdfColumnNames = ["gapPercentage"]
LUDdfColumnNames = ["latestRunUTCDateTime"]
LUNdfColumnNames = ["latestRunUTCDateTime"]


def packMonthString(m):
    m_int = int(m)
    if m_int <= 9:
        return '0' + str(m_int)
    else:
        return str(m_int)