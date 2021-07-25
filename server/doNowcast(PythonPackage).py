import numpy as np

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
    last4MonthsDispResultsdf = pd.DataFrame(columns=GLOBAL_VARS.last4MonthsDispResultsColumnNames)

    for obs_idx in range(len(outputArgs)):
        rowEntry = pd.Series(outputArgs[obs_idx], index=GLOBAL_VARS.gapdfColumnNames)
        gapdf = gapdf.append(rowEntry, ignore_index=True)

    gapdf.to_sql(GLOBAL_VARS.gapTableName, con=engine, if_exists='replace', index_label='obsIndex')

    last4MonthsDispResultsdf["FEDFUNDS"] = Mdf["FEDFUNDS"].iloc[-4:]
    last4MonthsDispResultsdf["TERMSPREAD"] = pd.to_numeric(MSdf["DGS10"].iloc[-4:]) - pd.to_numeric(MSdf["DGS1"].iloc[-4:])
    last4MonthsDispResultsdf["RISKSPREAD"] = pd.to_numeric(MSdf["BAA"].iloc[-4:]) - pd.to_numeric(MSdf["AAA"].iloc[-4:])
    last4MonthsDispResultsdf["UMCSENT"] = Mdf["UMCSENT"].iloc[-4:]
    last4MonthsDispResultsdf["UNRATE"] = Mdf["UNRATE"].iloc[-4:]
    last4MonthsDispResultsdf["CPIAUCSLPERC"] = (pd.to_numeric(Mdf["CPIAUCSL"].iloc[-5:]).pct_change(fill_method=None).iloc[-4:] * 100)
    last4MonthsDispResultsdf["INDPROPERC"] = (pd.to_numeric(Mdf["INDPRO"].iloc[-5:]).pct_change(fill_method=None).iloc[-4:] * 100)
    last4MonthsDispResultsdf["HOUSTPERC"] = (pd.to_numeric(Mdf["HOUST"].iloc[-5:]).pct_change(fill_method=None).iloc[-4:] * 100)
    last4MonthsDispResultsdf["SP500PERC"] = (pd.to_numeric(Mdf["SP500"].iloc[-5:]).pct_change(fill_method=None).iloc[-4:] * 100)

    last4MonthsDispResultsdf = last4MonthsDispResultsdf.replace(np.NaN, "None")

    last4MonthsDispResultsdf.to_sql(GLOBAL_VARS.last4MonthsDispResultsTableName, con=engine, if_exists='replace', index_label='obsIndex')

    LUNdf = pd.DataFrame(columns=GLOBAL_VARS.LUNdfColumnNames)
    updateSingletonUpdateTime(engine, LUNdf, currUTCTimeStr)

    engine.dispose()

    print("nowcast model run successful")

if __name__ == "__main__":
    doNowcast()
