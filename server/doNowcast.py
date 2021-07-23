import GLOBAL_VARS
import populateDatabase
from sqlalchemy import create_engine
import datetime
import pandas as pd
import nowcaster
import matlab


def updateSingletonUpdateTime(eng, LUNdf, currUTCTimeStr):
    dataRow = [currUTCTimeStr]
    rowEntry = pd.Series(dataRow, index=LUNdf.columns)
    LUNdf = LUNdf.append(rowEntry, ignore_index=True)
    LUNdf.to_sql(GLOBAL_VARS.latestNowcasterUpdateSingletonTableName, con=eng, if_exists='replace', index_label='obsIndex')


def doNowcast():
    populateDatabase.scrape_data()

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
        t = preProcNAN(Mdf[col].tolist())
        monthlyArgs.append(matlab.double(t, size=(len(t), 1)))

    for col in GLOBAL_VARS.MSdfColumnNames:
        t = preProcNAN(MSdf[col].tolist())
        monthlySpreadArgs.append(matlab.double(t, size=(len(t), 1)))

    for col in GLOBAL_VARS.QdfColumnNames:
        t = preProcNAN(Qdf[col].tolist())
        quarterlyArgs.append(matlab.double(t, size=(len(t), 1)))

    nowcasterAlg = nowcaster.initialize()

    outputArgs = nowcasterAlg.gap_calc(*(quarterlyArgs + monthlyArgs + monthlySpreadArgs))

    nowcasterAlg.terminate()

    gapdf = pd.DataFrame(columns=GLOBAL_VARS.gapdfColumnNames)
    last5MonthsMontlyResultsdf = Mdf.tail(5)

    for obs_idx in range(len(outputArgs)):
        rowEntry = pd.Series(outputArgs[obs_idx], index=GLOBAL_VARS.gapdfColumnNames)
        gapdf = gapdf.append(rowEntry, ignore_index=True)

    gapdf.to_sql(GLOBAL_VARS.gapTableName, con=engine, if_exists='replace', index_label='obsIndex')
    last5MonthsMontlyResultsdf.to_sql(GLOBAL_VARS.last5MonthsMonthlyResultsTableName, con=engine, if_exists='replace', index_label='obsIndex')

    LUNdf = pd.DataFrame(columns=GLOBAL_VARS.LUNdfColumnNames)

    updateSingletonUpdateTime(engine, LUNdf, currUTCTimeStr)

    engine.dispose()

    print("nowcast model run successful")

if __name__ == "__main__":
    doNowcast()
