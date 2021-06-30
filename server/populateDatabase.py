from sqlalchemy import create_engine
import psycopg2

engine = create_engine(
    'REMOVED',
    echo=False)

Mdf.to_sql('monthlyData', con=engine, if_exists='replace')

MSdf.to_sql('monthlySpreadData', con=engine, if_exists='replace')

Qdf.to_sql('quarterlyData', con=engine, if_exists='replace')

print(engine.execute('SELECT * FROM monthlyData').fetchone())
