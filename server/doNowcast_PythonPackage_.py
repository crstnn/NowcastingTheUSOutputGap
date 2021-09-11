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
    #populateDatabase.scrape_data()

    currUTCTimeStr = datetime.datetime.utcnow().strftime("%Y-%m-%d %H:%M:%S")

    engine = create_engine(
        GLOBAL_VARS.URI,
        echo=False)

    Mdf = pd.read_sql(GLOBAL_VARS.monthlyDataTableName, con=engine, index_col='obsIndex',
                      coerce_float=True).sort_values('obsIndex'). \
        replace('', float('nan')).replace('#NA', float('nan')).dropna(how='all')
    MSdf = pd.read_sql(GLOBAL_VARS.monthlySpreadDataTableName, con=engine, index_col='obsIndex',
                       coerce_float=True).sort_values('obsIndex'). \
        replace('', float('nan')).replace('#NA', float('nan')).dropna(how='all')
    Qdf = pd.read_sql(GLOBAL_VARS.quarterlyDataTableName, con=engine, index_col='obsIndex',
                      coerce_float=True).sort_values('obsIndex'). \
        replace('', float('nan')).replace('#NA', float('nan')).dropna(how='all')

    engine.dispose()

    monthlyArgs = []
    monthlySpreadArgs = []
    quarterlyArgs = []

    def preProcNAN(a):
        for idx in range(len(a)):
            if a[idx] == "#NA" or a[idx] == "":
                a[idx] = float("nan")
            elif not isinstance(a[idx], float):
                a[idx] = float(a[idx])
        return a

    for col in GLOBAL_VARS.MdfColumnNames:
        monthlyColumn = preProcNAN(Mdf[col].tolist())
        monthlyArgs.append(matlab.double(monthlyColumn, size=(len(monthlyColumn), 1)))

    for col in GLOBAL_VARS.MSdfColumnNames:
        monthlySpreadColumn = preProcNAN(MSdf[col].tolist())
        monthlySpreadArgs.append(matlab.double(monthlySpreadColumn, size=(len(monthlySpreadColumn), 1)))

    for col in GLOBAL_VARS.QdfColumnNames:
        quarterlyColumn = preProcNAN(Qdf[col].tolist())
        quarterlyArgs.append(matlab.double(quarterlyColumn, size=(len(quarterlyColumn), 1)))

    nowcasterAlg = nowcaster.initialize()

    outputArgs = nowcasterAlg.gap_calc(*(quarterlyArgs + monthlyArgs + monthlySpreadArgs))

    nowcasterAlg.terminate()

    gapdf = pd.DataFrame(columns=GLOBAL_VARS.gapdfColumnNames)

    for obs_idx in range(len(outputArgs)):
        rowEntry = pd.Series([*outputArgs[obs_idx], obs_idx < len(quarterlyColumn)-1], index=GLOBAL_VARS.gapdfColumnNames)
        gapdf = gapdf.append(rowEntry, ignore_index=True)

    engine = create_engine(
        GLOBAL_VARS.URI,
        echo=False)

    gapdf.to_sql(GLOBAL_VARS.gapTableName, con=engine, if_exists='replace', index_label='obsIndex')

    nowcastBase.updateLast4MonthsResults(engine, Mdf, MSdf)

    nowcastBase.updateSingletonUpdateTime(engine, currUTCTimeStr)

    engine.dispose()

    print("nowcast model run successful")

if __name__ == "__main__":
    doNowcast()
