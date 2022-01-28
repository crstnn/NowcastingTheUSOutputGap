import numpy as np
import pandas as pd
import GLOBAL_VARS

# bit flipped when nowcast is ran and serves data from temporary table.
isInNowcastUpdateState = False
isInDataUpdateState = False


def updateSingletonUpdateTime(engine, currUTCTimeStr, tableName=GLOBAL_VARS.latestNowcasterUpdateSingletonTableName):
    LUdf = pd.DataFrame(columns=GLOBAL_VARS.latestUpdatedfColumnNames)
    LUdf = LUdf.append(pd.Series([currUTCTimeStr], index=LUdf.columns), ignore_index=True)
    LUdf.to_sql(tableName, con=engine, if_exists='replace', index_label='index')


def updateLast4MonthsResults(engine, Mdf, MSdf, tableName=GLOBAL_VARS.last4MonthsDispResultsTableName):
    last4MonthsDispResultsdf = pd.DataFrame(columns=GLOBAL_VARS.last4MonthsDispResultsColumnNames).set_index('date')

    last4MonthsDispResultsdf["FEDFUNDS"] = Mdf["FEDFUNDS"].iloc[-4:]
    last4MonthsDispResultsdf["TERMSPREAD"] = pd.to_numeric(MSdf["DGS10"].iloc[-4:]) - pd.to_numeric(
        MSdf["DGS1"].iloc[-4:])
    last4MonthsDispResultsdf["RISKSPREAD"] = pd.to_numeric(MSdf["BAA"].iloc[-4:]) - pd.to_numeric(MSdf["AAA"].iloc[-4:])
    last4MonthsDispResultsdf["UMCSENT"] = Mdf["UMCSENT"].iloc[-4:]
    last4MonthsDispResultsdf["U2RATE"] = Mdf["U2RATE"].iloc[-4:]
    last4MonthsDispResultsdf["CPIAUCSLPERC"] = (
            pd.to_numeric(Mdf["CPIAUCSL"].iloc[-5:]).pct_change(fill_method=None).iloc[-4:] * 100)
    last4MonthsDispResultsdf["INDPROPERC"] = (
            pd.to_numeric(Mdf["INDPRO"].iloc[-5:]).pct_change(fill_method=None).iloc[-4:] * 100)
    last4MonthsDispResultsdf["HOUSTPERC"] = (
            pd.to_numeric(Mdf["HOUST"].iloc[-5:]).pct_change(fill_method=None).iloc[-4:] * 100)
    last4MonthsDispResultsdf["SP500PERC"] = (
            pd.to_numeric(Mdf["SP500"].iloc[-5:]).pct_change(fill_method=None).iloc[-4:] * 100)

    last4MonthsDispResultsdf = last4MonthsDispResultsdf.replace(np.NaN, "None")

    last4MonthsDispResultsdf.to_sql(tableName, con=engine, if_exists='replace')


def updateHistoricalNowcastsResults(engine, currUTCTimeStr, gapdf, tableName=GLOBAL_VARS.gapHistoricalDataTableName,
                                    singletonTableName=GLOBAL_VARS.latestHistoricalNowcastsSingletonTableName):
    dateUTC = currUTCTimeStr[:10]
    currentNowcastPeriod = gapdf.index[-GLOBAL_VARS.numberOfNowcastedAndForecastedValues]

    if engine.has_table(singletonTableName):
        yearAndQuarterOfLastUpdateUTC = float(pd.read_sql(singletonTableName, con=engine,
                                                          index_col='index')[GLOBAL_VARS.latestUpdatedfColumnNames[0]].iloc[0])
    else:  # only necessary on setup
        yearAndQuarterOfLastUpdateUTC = -1

    if not engine.has_table(GLOBAL_VARS.oldHistoricalQuartersDataTableName):  # only on initial setup
        pd.DataFrame(columns=GLOBAL_VARS.oldHistoricalQuartersDataColumnNames) \
            .to_sql(con=engine, name=GLOBAL_VARS.oldHistoricalQuartersDataTableName,
                    if_exists='replace', index_label='index')

    if not engine.has_table(tableName):  # only on initial setup
        pd.DataFrame(columns=GLOBAL_VARS.gapHistoricaldfColumnNames).set_index('date') \
            .to_sql(con=engine, name=tableName, if_exists='replace')

    if currentNowcastPeriod > yearAndQuarterOfLastUpdateUTC:  # isNewQuarter

        # create new table in the database for the previous quarter's historical nowcasts
        historicalNowcastsdf = pd.read_sql(tableName, con=engine, index_col='date',
                                           coerce_float=True)

        oldHistoricNowcastsTableName = tableName + str(yearAndQuarterOfLastUpdateUTC)

        historicalNowcastsdf.to_sql(oldHistoricNowcastsTableName, con=engine, if_exists='replace')

    oldHistoricNowcastsTableName = tableName + str(yearAndQuarterOfLastUpdateUTC)

    # create new historical nowcast date in list of old dates
    oldHistoricalQuartersdf = pd.read_sql(GLOBAL_VARS.oldHistoricalQuartersDataTableName, index_col='index',
                                          con=engine)

    oldHistoricalQuartersdf = \
        oldHistoricalQuartersdf.append(pd.Series([oldHistoricNowcastsTableName],
                                                 index=GLOBAL_VARS.oldHistoricalQuartersDataColumnNames),
                                       ignore_index=True)

    oldHistoricalQuartersdf.to_sql(GLOBAL_VARS.oldHistoricalQuartersDataTableName, con=engine,
                               if_exists='replace')

        # # empty latest historical nowcasts table
        # pd.DataFrame(columns=GLOBAL_VARS.gapHistoricaldfColumnNames).set_index('date') \
        #     .to_sql(con=engine, name=tableName, if_exists='replace')

    historicalNowcastsdf = pd.read_sql(tableName, con=engine, index_col='date',
                                       coerce_float=True)

    historicalNowcastsdf.loc[dateUTC] = \
        [gapdf[GLOBAL_VARS.gapdfColumnNames[1]][gapdf.index[-GLOBAL_VARS.numberOfNowcastedAndForecastedValues]]]

    historicalNowcastsdf.to_sql(tableName, con=engine, if_exists='replace')

    updateSingletonUpdateTime(engine, str(currentNowcastPeriod), singletonTableName)


def updateTEMPORARYHistoricalNowcastsResults(engine, currUTCTimeStr, gapdf,
                                             tableName=GLOBAL_VARS.TEMPORARYgapHistoricalDataTableName,
                                             singletonTableName=GLOBAL_VARS.TEMPORARYlatestHistoricNowcastsSingletonTableName):
    dateUTC = currUTCTimeStr[:10]
    currentNowcastPeriod = gapdf.index[-GLOBAL_VARS.numberOfNowcastedAndForecastedValues]

    if engine.has_table(singletonTableName):
        print(pd.read_sql(singletonTableName, con=engine))
        yearAndQuarterOfLastUpdateUTC = float(pd.read_sql(singletonTableName, con=engine,
                                                          index_col='index')[
                                                  GLOBAL_VARS.latestUpdatedfColumnNames[0]].iloc[0])
    else:  # only necessary on setup
        yearAndQuarterOfLastUpdateUTC = -1

    if currentNowcastPeriod > yearAndQuarterOfLastUpdateUTC or not engine.has_table(tableName):  # isNewQuarter

        # empty latest historical nowcasts table
        pd.DataFrame(columns=GLOBAL_VARS.gapHistoricaldfColumnNames).set_index('date') \
            .to_sql(con=engine, name=tableName, if_exists='replace')

    historicalNowcastsdf = pd.read_sql(tableName, con=engine, index_col='date',
                                       coerce_float=True)

    historicalNowcastsdf.loc[dateUTC] = \
        [gapdf[GLOBAL_VARS.gapdfColumnNames[1]][gapdf.index[-GLOBAL_VARS.numberOfNowcastedAndForecastedValues]]]

    historicalNowcastsdf.to_sql(tableName, con=engine, if_exists='replace')
