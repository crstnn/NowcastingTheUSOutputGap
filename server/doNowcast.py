import populateDatabase
from sqlalchemy import create_engine
import pandas as pd
import ctypes

populateDatabase.scrape_data()

engine = create_engine(
    populateDatabase.URI,
    echo=False)

Mdf = pd.DataFrame(columns=populateDatabase.MdfColumnNames)
MSdf = pd.DataFrame(columns=populateDatabase.MSdfColumnNames)
Qdf = pd.DataFrame(columns=populateDatabase.QdfColumnNames)


Mdf = Mdf.read_sql(populateDatabase.monthlyDataTableName, con=engine, index_col='obsIndex',
                   coerce_float=True).sort_values('obsIndex')
MSdf = MSdf.read_sql(populateDatabase.monthlySpreadDataTableName, con=engine, index_col='obsIndex',
                     coerce_float=True).sort_values('obsIndex')
Qdf = Qdf.read_sql(populateDatabase.quarterlyDataTableName, con=engine, index_col='obsIndex',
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


