import GLOBAL_VARS
from sqlalchemy import create_engine
import pandas as pd
import ctypes
import numpy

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
    rows = 1
    cols = len(arr)
    numEl = rows * cols

    array = (ctypes.c_double * len(arr))(*arr)

    size_list = [rows, cols]
    size = (ctypes.c_int * len(size_list))(*size_list)

    allocatedSize = numEl
    numDimensions = 2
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
    retVal = create_EMX_array2([])


    for inp in inputArgs:
        print("_________________________________________________________________________________________________")
        print(getattr(inp.contents, "size")[0])
        print(getattr(inp.contents, "size")[1])

    for v in range(len(inputArgs)):
        for f in inputArgs[v].contents._fields_:
            print(getattr(inputArgs[v].contents, f[0]))

    #     for i in (range(getattr(inp.contents, "size")[0])):
    #         print(getattr(inp.contents, "data")[i])

    nowcastAlg(*inputArgs, retVal)

    print("VVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVV")

    # print(inputArgs[0].contents._fields_)
    # print(getattr(inputArgs[0].contents, "size"))

    # for v in range(len(inputArgs)):
    #     for f in inputArgs[v].contents._fields_:
    #         print(getattr(inputArgs[v].contents, f[0]))

    # for inp in inputArgs:
    #     print("++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++")
    #     print(getattr(inp.contents, "size")[0])
    #     print(getattr(inp.contents, "size")[1])
    #

    # print(inputArgs)
    # print(getattr(retVal.contents, "size")[0])
    # print(getattr(retVal.contents, "size")[1])
    #
    # for i in (range(getattr(retVal.contents, "size")[0])):
    #     print(getattr(retVal.contents, "data")[i])

if __name__ == "__main__":
    performNowcast()
