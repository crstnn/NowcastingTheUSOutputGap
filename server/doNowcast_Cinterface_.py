import datetime
import GLOBAL_VARS
import nowcastBase
import populateDatabase
from sqlalchemy import create_engine
import pandas as pd
import ctypes
import os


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

def create_EMX_array2(arr):
    rows = len(arr)
    numEl = rows

    array = (ctypes.c_double * len(arr))(*arr)

    size_list = [rows]
    size = (ctypes.c_int * len(size_list))(*size_list)

    allocatedSize = numEl
    numDimensions = 1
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
    populateDatabase.scrape_data()

    nowcastBase.isInUpdateState = True

    currUTCTimeStr = datetime.datetime.utcnow().strftime("%Y-%m-%d %H:%M:%S")

    engine = create_engine(
        GLOBAL_VARS.URI,
        echo=False)

    Mdf = pd.read_sql(GLOBAL_VARS.monthlyDataTableName, con=engine, index_col='date',
                      coerce_float=True).replace('', float('nan')).\
                        replace('#NA', float('nan')).dropna(how='all').astype(float)
    MSdf = pd.read_sql(GLOBAL_VARS.monthlySpreadDataTableName, con=engine, index_col='date',
                       coerce_float=True).replace('', float('nan')).\
                        replace('#NA', float('nan')).dropna(how='all').astype(float)
    Qdf = pd.read_sql(GLOBAL_VARS.quarterlyDataTableName, con=engine, index_col='date',
                      coerce_float=True).replace('', float('nan')).\
        replace('#NA', float('nan')).dropna(how='all').astype(float)

    engine.dispose()

    monthlyArgs = []
    monthlySpreadArgs = []
    quarterlyArgs = []


    for col in GLOBAL_VARS.MdfColumnNames[1:]:
        monthlyColumn = Mdf[col].to_list()
        monthlyArgs.append(create_EMX_array2(monthlyColumn))

    for col in GLOBAL_VARS.MSdfColumnNames[1:]:
        monthlySpreadColumn = MSdf[col].to_list()
        monthlySpreadArgs.append(create_EMX_array2(monthlySpreadColumn))

    for col in GLOBAL_VARS.QdfColumnNames[1:]:
        quarterlyColumn = Qdf[col].to_list()
        quarterlyArgs.append(create_EMX_array2(quarterlyColumn))


    if os.name == "nt":
        print("gap_calc.dll about to load")
        nowcastAlg = ctypes.cdll.LoadLibrary('./codegen/dll/gap_calc/gap_calc.dll').gap_calc
        print("gap_calc.dll loaded")
    elif os.name == "posix":
        print("gap_calc.so about to load")
        nowcastAlg = ctypes.cdll.LoadLibrary('./codegen/dll/gap_calc/gap_calc.so').gap_calc
        print("gap_calc.so loaded")
    else:
        raise OSError('Code invoked on the wrong operating system')


    nowcastAlg.argtypes = [ctypes.POINTER(DataStruct)] * 13
    nowcastAlg.restype = None

    inputArgs = quarterlyArgs + monthlyArgs + monthlySpreadArgs
    retVal = create_Empty_EMX_array()

    print("about to run nowcasting algorithm")
    nowcastAlg(*inputArgs, retVal)
    print("nowcasting algorithm ran")

    gapdf = pd.DataFrame(columns=GLOBAL_VARS.gapdfColumnNames)

    year_quarter = GLOBAL_VARS.ESTIMATION_ANCHOR_YEAR
    for obs_idx in range(getattr(retVal.contents, "size")[0]):
        print(getattr(retVal.contents, "data")[obs_idx])
        rowEntry = pd.Series([year_quarter, getattr(retVal.contents, "data")[obs_idx], obs_idx < len(quarterlyColumn)-1], index=GLOBAL_VARS.gapdfColumnNames)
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
    for obs_idx in range(getattr(retVal.contents, "size")[0]):
        print(getattr(retVal.contents, "data")[obs_idx])
        rowEntry = pd.Series([year_quarter, getattr(retVal.contents, "data")[obs_idx], bool(obs_idx < len(quarterlyColumn)-1)], index=GLOBAL_VARS.gapdfColumnNames)
        gapdf = gapdf.append(rowEntry, ignore_index=True)
        year_quarter += 0.25

    gapdf = gapdf.set_index('date')

    gapdf.to_sql(GLOBAL_VARS.TEMPORARYgapTableName, con=engine, if_exists='replace', index_label='obsIndex')

    nowcastBase.updateLast4MonthsResults(engine, Mdf, MSdf, GLOBAL_VARS.TEMPORARYlast4MonthsDispResultsTableName)

    nowcastBase.updateSingletonUpdateTime(engine, currUTCTimeStr, GLOBAL_VARS.TEMPORARYlatestNowcasterUpdateSingletonTableName)

    nowcastBase.updateHistoricalNowcastsResults(engine, currUTCTimeStr, gapdf,
                                                GLOBAL_VARS.TEMPORARYgapHistoricalDataTableName,
                                                GLOBAL_VARS.TEMPORARYlatestHistoricNowcastsSingletonTableName)

    populateDatabase.write_recession_to_database(GLOBAL_VARS.TEMPORARYrecessionsDataTableName, pd.DataFrame(columns=GLOBAL_VARS.RECSdfColumnNames), engine)

    engine.dispose()

    ######################################################################################

    print("nowcast model run successful")

if __name__ == "__main__":
    performNowcast()
