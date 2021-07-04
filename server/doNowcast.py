import ctypes
import populateDatabase
from sqlalchemy import create_engine
import pandas as pd
from ctypes import *
import os

# populateDatabase.scrape_data()

engine = create_engine(
    populateDatabase.URI,
    echo=False)

Mdf = pd.read_sql(populateDatabase.monthlyDataTableName, con=engine, index_col='obsIndex',
                  coerce_float=True).sort_values('obsIndex')
MSdf = pd.read_sql(populateDatabase.monthlySpreadDataTableName, con=engine, index_col='obsIndex',
                   coerce_float=True).sort_values('obsIndex')
Qdf = pd.read_sql(populateDatabase.quarterlyDataTableName, con=engine, index_col='obsIndex',
                  coerce_float=True).sort_values('obsIndex')

monthlyArgs = []
monthlySpreadArgs = []
quarterlyArgs = []

for col in populateDatabase.MdfColumnNames:
    monthlyArgs.append(Mdf[col].tolist())

for col in populateDatabase.MSdfColumnNames:
    monthlySpreadArgs.append(MSdf[col].tolist())

for col in populateDatabase.QdfColumnNames:
    quarterlyArgs.append(Qdf[col].tolist())

os.add_dll_directory(str(os.getcwd()) + '\codegen')

nowcastAlg = ctypes.cdll.LoadLibrary(r'.\codegen\dll\RUN_ME\RUN_ME.dll')

nowcastAlg.RUN_ME.argtypes = [POINTER(POINTER(c_double))] * 12
nowcastAlg.RUN_ME.restype = [POINTER(POINTER(c_double))] * 2

nowcastAlg.RUN_ME(*[monthlyArgs, monthlySpreadArgs, quarterlyArgs])
