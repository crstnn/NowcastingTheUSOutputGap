import numpy as np
import pandas as pd
import GLOBAL_VARS

# bit flipped when nowcast is ran and serves data from temporary table.
isInUpdateState = False


def updateSingletonUpdateTime(engine, currUTCTimeStr, tableName=GLOBAL_VARS.latestNowcasterUpdateSingletonTableName):
    LUdf = pd.DataFrame(columns=GLOBAL_VARS.latestUpdatedfColumnNames)
    dataRow = [currUTCTimeStr]
    rowEntry = pd.Series(dataRow, index=LUdf.columns)
    LUdf = LUdf.append(rowEntry, ignore_index=True)
    LUdf.to_sql(tableName, con=engine, if_exists='replace', index_label='obsIndex')


def updateLast4MonthsResults(engine, Mdf, MSdf, tableName=GLOBAL_VARS.last4MonthsDispResultsTableName):
    last4MonthsDispResultsdf = pd.DataFrame(columns=GLOBAL_VARS.last4MonthsDispResultsColumnNames)
    last4MonthsDispResultsdf["FEDFUNDS"] = Mdf["FEDFUNDS"].iloc[-4:]
    last4MonthsDispResultsdf["TERMSPREAD"] = pd.to_numeric(MSdf["DGS10"].iloc[-4:]) - pd.to_numeric(
        MSdf["DGS1"].iloc[-4:])
    last4MonthsDispResultsdf["RISKSPREAD"] = pd.to_numeric(MSdf["BAA"].iloc[-4:]) - pd.to_numeric(MSdf["AAA"].iloc[-4:])
    last4MonthsDispResultsdf["UMCSENT"] = Mdf["UMCSENT"].iloc[-4:]
    last4MonthsDispResultsdf["UNRATE"] = Mdf["UNRATE"].iloc[-4:]
    last4MonthsDispResultsdf["CPIAUCSLPERC"] = (
            pd.to_numeric(Mdf["CPIAUCSL"].iloc[-5:]).pct_change(fill_method=None).iloc[-4:] * 100)
    last4MonthsDispResultsdf["INDPROPERC"] = (
            pd.to_numeric(Mdf["INDPRO"].iloc[-5:]).pct_change(fill_method=None).iloc[-4:] * 100)
    last4MonthsDispResultsdf["HOUSTPERC"] = (
            pd.to_numeric(Mdf["HOUST"].iloc[-5:]).pct_change(fill_method=None).iloc[-4:] * 100)
    last4MonthsDispResultsdf["SP500PERC"] = (
            pd.to_numeric(Mdf["SP500"].iloc[-5:]).pct_change(fill_method=None).iloc[-4:] * 100)

    last4MonthsDispResultsdf = last4MonthsDispResultsdf.replace(np.NaN, "None")

    last4MonthsDispResultsdf.to_sql(tableName, con=engine, if_exists='replace',
                                    index_label='obsIndex')


def updateHistoricalNowcastsResults(engine, currUTCTimeStr, gapdf, tableName=GLOBAL_VARS.gapHistoricDataTableName):
    dateUTC = currUTCTimeStr[:10]


    def doesTableExist(tableName):
        return engine.has_table(tableName)

    if doesTableExist(GLOBAL_VARS.latestHistoricNowcastsSingletonTableName):
        timeOfLastUpdateUTC = pd.read_sql(GLOBAL_VARS.latestHistoricNowcastsSingletonTableName, con=engine,
                                          index_col='obsIndex')[GLOBAL_VARS.latestUpdatedfColumnNames[0]].iloc[0][:10]
    else: # only necessary on setup
        timeOfLastUpdateUTC = "0000-00-00"

    def isNewQuarter():
        monthOfLastUpdateUTC = int(timeOfLastUpdateUTC[5:7])
        currentMonth = int(dateUTC[5:7])
        return currentMonth in [1, 5, 9] and currentMonth > monthOfLastUpdateUTC

    if not doesTableExist(GLOBAL_VARS.gapHistoricDataTableName) or isNewQuarter():
        pd.DataFrame(columns=GLOBAL_VARS.gapHistoricdfColumnNames) \
            .to_sql(con=engine, name=GLOBAL_VARS.gapHistoricDataTableName, if_exists='replace', index_label='obsIndex')


    historicNowcastsdf = pd.read_sql(GLOBAL_VARS.gapHistoricDataTableName, con=engine, index_col='obsIndex',
                                     coerce_float=True).sort_values('obsIndex')

    print(historicNowcastsdf)

    dataRow = [dateUTC, gapdf[GLOBAL_VARS.gapdfColumnNames[0]][gapdf.index[-GLOBAL_VARS.numberOfNowcastedAndForecastedValues]], True]

    if dateUTC not in getattr(historicNowcastsdf, GLOBAL_VARS.gapHistoricdfColumnNames[0]).values:
        print("date not currently on table")
        rowEntry = pd.Series(dataRow, index=historicNowcastsdf.columns)
        historicNowcastsdf = historicNowcastsdf.append(rowEntry, ignore_index=True)
        print(rowEntry)
    else:
        print("date currently on table. Therefore replaced")
        historicNowcastsdf[getattr(historicNowcastsdf, GLOBAL_VARS.gapHistoricdfColumnNames[0]) == dateUTC[:7]] = dataRow
        print(getattr(historicNowcastsdf, GLOBAL_VARS.gapHistoricdfColumnNames[0]) == dateUTC)

    historicNowcastsdf.to_sql(tableName, con=engine, if_exists='replace', index_label='obsIndex')

    updateSingletonUpdateTime(engine, currUTCTimeStr, GLOBAL_VARS.latestHistoricNowcastsSingletonTableName)
