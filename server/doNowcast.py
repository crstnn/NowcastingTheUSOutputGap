import populateDatabase
from sqlalchemy import create_engine
import pandas as pd
import matlab
import nowcaster

def doNowcast():
    # populateDatabase.scrape_data()

    gapTableName = "gap"

    engine = create_engine(
        populateDatabase.URI,
        echo=False)

    Mdf = pd.read_sql(populateDatabase.monthlyDataTableName, con=engine, index_col='obsIndex',
                      coerce_float=True).sort_values('obsIndex').replace('', float('nan')).replace('#NA', float('nan')).dropna(how='all')
    MSdf = pd.read_sql(populateDatabase.monthlySpreadDataTableName, con=engine, index_col='obsIndex',
                       coerce_float=True).sort_values('obsIndex').replace('', float('nan')).replace('#NA', float('nan')).dropna(how='all')
    Qdf = pd.read_sql(populateDatabase.quarterlyDataTableName, con=engine, index_col='obsIndex',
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


    for col in populateDatabase.MdfColumnNames:
        t = preProcNAN(Mdf[col].tolist())
        monthlyArgs.append((matlab.double(t, size=(len(t), 1))))

    for col in populateDatabase.MSdfColumnNames:
        t = preProcNAN(MSdf[col].tolist())
        monthlySpreadArgs.append((matlab.double(t, size=(len(t), 1))))

    for col in populateDatabase.QdfColumnNames:
        t = preProcNAN(Qdf[col].tolist())
        quarterlyArgs.append((matlab.double(t, size=(len(t), 1))))

    nowcasterAlg = nowcaster.initialize()

    outputArgs = nowcasterAlg.gap_calc(*(quarterlyArgs + monthlyArgs + monthlySpreadArgs))

    nowcasterAlg.terminate()

    gapdfColumns = ["gapPercentage"]

    gapdf = pd.DataFrame(columns=gapdfColumns)

    for obs_idx in range(len(outputArgs)):
        rowEntry = pd.Series(outputArgs[obs_idx], index=gapdfColumns)
        gapdf = gapdf.append(rowEntry, ignore_index=True)

    gapdf.to_sql(gapTableName, con=engine, if_exists='replace', index_label='obsIndex')

if __name__ == "__main__":
    doNowcast()
