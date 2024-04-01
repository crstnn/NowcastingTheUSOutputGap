import ctypes
import os

import pandas as pd
from sqlalchemy import create_engine

import GLOBAL_VARS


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


if os.name == "nt":
    print("test_func.dll about to load")
    nowcastAlg = ctypes.cdll.LoadLibrary('./c_code/dll/test_func_two/test_func_two.dll').test_func_two
    print("test_func.dll loaded")
elif os.name == "posix":
    print("test_func.so about to load")
    nowcastAlg = ctypes.cdll.LoadLibrary('./c_code/dll/test_func_two/test_func_two.so').test_func_two
    print("test_func.so loaded")

engine = create_engine(
    GLOBAL_VARS.URI,
    echo=False)

Mdf = pd.read_sql(GLOBAL_VARS.monthly_table_name, con=engine, index_col='obsIndex',
                  coerce_float=True).sort_values('obsIndex').replace('', float('nan')). \
    replace('#NA', float('nan')).dropna(how='all').astype(float)
MSdf = pd.read_sql(GLOBAL_VARS.monthly_spread_table_name, con=engine, index_col='obsIndex',
                   coerce_float=True).sort_values('obsIndex').replace('', float('nan')). \
    replace('#NA', float('nan')).dropna(how='all').astype(float)
Qdf = pd.read_sql(GLOBAL_VARS.quarterly_table_name, con=engine, index_col='obsIndex',
                  coerce_float=True).sort_values('obsIndex').replace('', float('nan')). \
    replace('#NA', float('nan')).dropna(how='all').astype(float)

engine.dispose()

monthlyArgs = []
monthlySpreadArgs = []
quarterlyArgs = []

for col in GLOBAL_VARS.m_df_column_names:
    t = Mdf[col].to_list()
    monthlyArgs.append(create_EMX_array(t))

for col in GLOBAL_VARS.m_s_df_column_names:
    t = MSdf[col].to_list()
    monthlySpreadArgs.append(create_EMX_array(t))

for col in GLOBAL_VARS.q_df_column_names:
    t = Qdf[col].to_list()
    quarterlyArgs.append(create_EMX_array(t))

nowcastAlg.argtypes = [ctypes.POINTER(DataStruct)] * 13
nowcastAlg.restype = None

inputArgs = quarterlyArgs + monthlyArgs + monthlySpreadArgs

retEMX = create_Empty_EMX_array()

nowcastAlg(*inputArgs, retEMX)

print("\nafter retEMX __________________________")
print(getattr(retEMX.contents, "size")[0])
print(getattr(retEMX.contents, "size")[1])

print("\noutput")
for i in (range(getattr(retEMX.contents, "size")[0])):
    print(getattr(retEMX.contents, "data")[i])
