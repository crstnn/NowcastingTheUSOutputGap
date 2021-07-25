import datetime

import numpy as np

import GLOBAL_VARS
from sqlalchemy import create_engine
import pandas as pd
import ctypes


def updateSingletonUpdateTime(eng, LUNdf, currUTCTimeStr):
    dataRow = [currUTCTimeStr]
    rowEntry = pd.Series(dataRow, index=LUNdf.columns)
    LUNdf = LUNdf.append(rowEntry, ignore_index=True)
    LUNdf.to_sql(GLOBAL_VARS.latestNowcasterUpdateSingletonTableName, con=eng, if_exists='replace', index_label='obsIndex')


class DataStruct(ctypes.Structure):
    _fields_ = [
        ('data', ctypes.POINTER(ctypes.c_double)),
        ('size', ctypes.POINTER(ctypes.c_int)),
        ('allocatedSize', ctypes.c_int),
        ('numDimensions', ctypes.c_int),
        ('canFreeData', ctypes.c_bool)
    ]

def create_EMX_array(arr):
    rows = len(arr)
    cols = 0
    numEl = rows

    array = (ctypes.c_double * len(arr))(*arr)

    size_list = [rows, cols]
    size = (ctypes.c_int * len(size_list))(*size_list)

    allocatedSize = numEl
    numDimensions = 2
    canFreeData = True
    return ctypes.pointer(DataStruct(array, size, allocatedSize, numDimensions, canFreeData))


def create_Empty_EMX_array():

    array = ctypes.POINTER(ctypes.c_double)()

    size_list = [0]
    size = (ctypes.c_int * len(size_list))(*size_list)

    allocatedSize = 0
    numDimensions = 1
    canFreeData = True
    return ctypes.pointer(DataStruct(array, size, allocatedSize, numDimensions, canFreeData))

def performNowcast():
    # populateDatabase.scrape_data()

    engine = create_engine(
        GLOBAL_VARS.URI,
        echo=False)

    Mdf = pd.read_sql(GLOBAL_VARS.monthlyDataTableName, con=engine, index_col='obsIndex',
                      coerce_float=True).sort_values('obsIndex').replace('', float('nan')).\
                        replace('#NA', float('nan')).dropna(how='all').astype(float)
    MSdf = pd.read_sql(GLOBAL_VARS.monthlySpreadDataTableName, con=engine, index_col='obsIndex',
                       coerce_float=True).sort_values('obsIndex').replace('', float('nan')).\
                        replace('#NA', float('nan')).dropna(how='all').astype(float)
    Qdf = pd.read_sql(GLOBAL_VARS.quarterlyDataTableName, con=engine, index_col='obsIndex',
                      coerce_float=True).sort_values('obsIndex').replace('', float('nan')).\
        replace('#NA', float('nan')).dropna(how='all').astype(float)

    engine.dispose()

    monthlyArgs = []
    monthlySpreadArgs = []
    quarterlyArgs = []


    for col in GLOBAL_VARS.MdfColumnNames:
        t = Mdf[col].to_list()
        monthlyArgs.append(create_EMX_array(t))

    for col in GLOBAL_VARS.MSdfColumnNames:
        t = MSdf[col].to_list()
        monthlySpreadArgs.append(create_EMX_array(t))

    for col in GLOBAL_VARS.QdfColumnNames:
        t = Qdf[col].to_list()
        quarterlyArgs.append(create_EMX_array(t))


    nowcastAlg = ctypes.cdll.LoadLibrary('./codegen/dll/gap_calc/gap_calc.dll').gap_calc

    nowcastAlg.argtypes = [ctypes.POINTER(DataStruct)] * 13
    nowcastAlg.restype = None

    inputArgs = quarterlyArgs + monthlyArgs + monthlySpreadArgs
    retVal = create_Empty_EMX_array()

    nowcastAlg(*inputArgs, retVal)

    # for i in (range(getattr(retVal.contents, "size")[0])):
    #     print(getattr(retVal.contents, "data")[i])

    gapdf = pd.DataFrame(columns=GLOBAL_VARS.gapdfColumnNames)
    last4MonthsDispResultsdf = pd.DataFrame(columns=GLOBAL_VARS.last4MonthsDispResultsColumnNames)

    for obs_idx in range(getattr(retVal.contents, "size")[0]):
        rowEntry = pd.Series(getattr(retVal.contents, "data")[obs_idx], index=GLOBAL_VARS.gapdfColumnNames)
        gapdf = gapdf.append(rowEntry, ignore_index=True)

    engine = create_engine(
        GLOBAL_VARS.URI,
        echo=False)

    gapdf.to_sql(GLOBAL_VARS.gapTableName, con=engine, if_exists='replace', index_label='obsIndex')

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

    last4MonthsDispResultsdf.to_sql(GLOBAL_VARS.last4MonthsDispResultsTableName, con=engine, if_exists='replace',
                                    index_label='obsIndex')

    LUNdf = pd.DataFrame(columns=GLOBAL_VARS.LUNdfColumnNames)
    currUTCTimeStr = datetime.datetime.utcnow().strftime("%Y-%m-%d %H:%M:%S")
    updateSingletonUpdateTime(engine, LUNdf, currUTCTimeStr)

    engine.dispose()

if __name__ == "__main__":
    performNowcast()
