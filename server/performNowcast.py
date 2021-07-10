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
    array = arr.ctypes.data_as(ctypes.POINTER(ctypes.c_double))  # fairly sure is right
    size = ctypes.pointer(ctypes.c_int(len(arr)))
    allocatedSize = ctypes.c_int(len(arr)).value
    numDimensions = 2
    canFreeData = True
    return ctypes.pointer(DataStruct(array, size, allocatedSize, numDimensions, canFreeData))

def performNowcast():

    # populateDatabase.scrape_data()

    engine = create_engine(
        GLOBAL_VARS.URI,
        echo=False)

    Mdf = pd.read_sql(GLOBAL_VARS.monthlyDataTableName, con=engine, index_col='obsIndex',
                      coerce_float=True).sort_values('obsIndex').replace('', float('nan')).replace('#NA', float('nan')).dropna(how='all')
    MSdf = pd.read_sql(GLOBAL_VARS.monthlySpreadDataTableName, con=engine, index_col='obsIndex',
                       coerce_float=True).sort_values('obsIndex').replace('', float('nan')).replace('#NA', float('nan')).dropna(how='all')
    Qdf = pd.read_sql(GLOBAL_VARS.quarterlyDataTableName, con=engine, index_col='obsIndex',
                      coerce_float=True).sort_values('obsIndex').replace('', float('nan')).replace('#NA', float('nan')).dropna(how='all')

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
        t = Mdf[col].to_numpy()
        monthlyArgs.append(create_EMX_array(t))

    for col in GLOBAL_VARS.MSdfColumnNames:
        t = MSdf[col].to_numpy()
        monthlySpreadArgs.append(create_EMX_array(t))

    for col in GLOBAL_VARS.QdfColumnNames:
        t = Qdf[col].to_numpy()
        quarterlyArgs.append(create_EMX_array(t))

    nowcastAlg = ctypes.cdll.LoadLibrary('./codegen/dll/gap_calc/gap_calc.dll')

    nowcastAlg.gap_calc.argtypes = [ctypes.POINTER(DataStruct) for _ in range(12)]
    nowcastAlg.gap_calc.restype = None

    retVal = create_EMX_array(numpy.array([]))

    nowcastAlg.gap_calc(*(monthlyArgs + monthlySpreadArgs + quarterlyArgs), retVal)

    t = retVal

if __name__ == "__main__":
    performNowcast()
