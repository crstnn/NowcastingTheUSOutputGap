import numpy as np
import GLOBAL_VARS
import nowcastBase
import populateDatabase
from sqlalchemy import create_engine
import datetime
import pandas as pd
import nowcaster
import matlab


def doNowcast():
    # populateDatabase.scrape_data()

    nowcastBase.isInUpdateState = True

    currUTCTimeStr = datetime.datetime.utcnow().strftime("%Y-%m-%d %H:%M:%S")

    engine = create_engine(
        GLOBAL_VARS.URI,
        echo=False)

    Mdf = pd.read_sql(GLOBAL_VARS.monthlyDataTableName, con=engine, index_col='date',
                      coerce_float=True).replace('', float('nan')).\
                        replace('#NA', float('nan')).dropna(how='all')
    MSdf = pd.read_sql(GLOBAL_VARS.monthlySpreadDataTableName, con=engine, index_col='date',
                       coerce_float=True).replace('', float('nan')).\
                        replace('#NA', float('nan')).dropna(how='all')
    Qdf = pd.read_sql(GLOBAL_VARS.quarterlyDataTableName, con=engine, index_col='date',
                      coerce_float=True).replace('', float('nan')).\
                        replace('#NA', float('nan')).dropna(how='all')

    engine.dispose()

    monthlyArgs = []
    monthlySpreadArgs = []
    quarterlyArgs = []

    def preProcNaN(a):
        for idx in range(len(a)):
            if a[idx] == "#NA" or a[idx] == "":
                a[idx] = float("nan")
            elif not isinstance(a[idx], float):
                a[idx] = float(a[idx])
        return a

    for col in GLOBAL_VARS.MdfColumnNames[1:]:
        monthlyColumn = preProcNaN(Mdf[col].tolist())
        monthlyArgs.append(matlab.double(monthlyColumn, size=(len(monthlyColumn), 1)))

    for col in GLOBAL_VARS.MSdfColumnNames[1:]:
        monthlySpreadColumn = preProcNaN(MSdf[col].tolist())
        monthlySpreadArgs.append(matlab.double(monthlySpreadColumn, size=(len(monthlySpreadColumn), 1)))

    for col in GLOBAL_VARS.QdfColumnNames[1:]:
        quarterlyColumn = preProcNaN(Qdf[col].tolist())
        quarterlyArgs.append(matlab.double(quarterlyColumn, size=(len(quarterlyColumn), 1)))

    nowcasterAlg = nowcaster.initialize()

    outputArgs = nowcasterAlg.gap_calc(*(quarterlyArgs + monthlyArgs + monthlySpreadArgs))

    nowcasterAlg.terminate()

    gapdf = pd.DataFrame(columns=GLOBAL_VARS.gapdfColumnNames)


    year_quarter = GLOBAL_VARS.ESTIMATION_ANCHOR_YEAR
    for obs_idx in range(len(outputArgs)):
        rowEntry = pd.Series([year_quarter, *outputArgs[obs_idx], obs_idx < len(quarterlyColumn)-1], index=GLOBAL_VARS.gapdfColumnNames)
        gapdf = gapdf.append(rowEntry, ignore_index=True)
        year_quarter += 0.25

    engine = create_engine(
        GLOBAL_VARS.URI,
        echo=False)

    gapdf = gapdf.set_index('date')

    gapdf.to_sql(GLOBAL_VARS.gapTableName, con=engine, if_exists='replace')

    nowcastBase.updateLast4MonthsResults(engine, Mdf, MSdf)

    nowcastBase.updateSingletonUpdateTime(engine, currUTCTimeStr, GLOBAL_VARS.latestNowcasterUpdateSingletonTableName)

    nowcastBase.updateHistoricalNowcastsResults(engine, currUTCTimeStr, gapdf)

    nowcastBase.isInUpdateState = False

    engine.dispose()

    ########################### write to temporary table ###############################

    engine = create_engine(
        GLOBAL_VARS.URI,
        echo=False)

    gapdf = pd.DataFrame(columns=GLOBAL_VARS.gapdfColumnNames)

    year_quarter = GLOBAL_VARS.ESTIMATION_ANCHOR_YEAR
    for obs_idx in range(len(outputArgs)):
        rowEntry = pd.Series([year_quarter, *outputArgs[obs_idx], obs_idx < len(quarterlyColumn)-1], index=GLOBAL_VARS.gapdfColumnNames)
        gapdf = gapdf.append(rowEntry, ignore_index=True)
        year_quarter += 0.25

    gapdf = gapdf.set_index('date')

    gapdf.to_sql(GLOBAL_VARS.TEMPORARYgapTableName, con=engine, if_exists='replace')

    nowcastBase.updateLast4MonthsResults(engine, Mdf, MSdf, GLOBAL_VARS.TEMPORARYlast4MonthsDispResultsTableName)

    nowcastBase.updateSingletonUpdateTime(engine, currUTCTimeStr, GLOBAL_VARS.TEMPORARYlatestNowcasterUpdateSingletonTableName)

    nowcastBase.updateHistoricalNowcastsResults(engine, currUTCTimeStr, gapdf,
                                                GLOBAL_VARS.TEMPORARYgapHistoricalDataTableName,
                                                GLOBAL_VARS.TEMPORARYlatestHistoricNowcastsSingletonTableName)

    populateDatabase.write_recession_to_database(GLOBAL_VARS.TEMPORARYrecessionsDataTableName,
                                                 pd.DataFrame(columns=GLOBAL_VARS.RECSdfColumnNames), engine)

    engine.dispose()

    ######################################################################################

    print("nowcast model run successful")

if __name__ == "__main__":
    doNowcast()
