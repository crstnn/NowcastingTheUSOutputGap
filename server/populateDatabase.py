from sqlalchemy import create_engine
import requests
import datetime
from bs4 import BeautifulSoup
import lxml
import yfinance as yf
import pandas as pd
import numpy as np
import calendar
import GLOBAL_VARS
import nowcastBase

DATE_TODAY = datetime.datetime.utcnow()

FREQUENCY_M = 'm'
FREQUENCY_Q = 'q'
OBSERVATION_START = "1967-01-01"
FRED_OB_LIMIT = 100000
FRED_OB_ORD = 'asc'


class MONTHLY_SERIES_QUANDL_ID:
    SANDP_500_REAL = 'MULTPL/SP500_REAL_PRICE_MONTH.json'
    CONSUMER_SENTIMENT = 'UMICH/SOC1.json'


class MONTHLY_SERIES_ID:
    EFFECTIVE_FED_FUND_RATE = 'FEDFUNDS'  # FRED
    UNEMPLOYMENT_RATE = 'U2RATE'  # FRED
    CONSUMER_PRICE_INDEX_FOR_ALL_URBAN_CONSUMERS = 'CPIAUCSL'  # FRED
    INDUSTRIAL_PRODUCTION_INDEX = 'INDPRO'  # FRED
    HOUSING_STARTS = 'HOUST'
    SANDP_500 = 'SP500'  # FRED


class QUARTERLY_SERIES_ID:
    RGDP = 'GDPC1'  # FRED


class Y_CHARTS_URL:
    UMCSENT = "https://ycharts.com/indicators/us_consumer_sentiment_index"


class MONTHLY_SPREAD_SERIES_ID:
    BAA_CORP_BOND = 'BAA'  # FRED
    AAA_CORP_BOND = 'AAA'  # FRED
    TEN_YEAR_CONST_MATURITY_RATE = 'DGS10'  # FRED
    ONE_YEAR_CONST_MATURITY_RATE = 'DGS1'  # FRED


convertFREDRequestListToObservationJSON = lambda o: o.json()['observations']
getCurrFREDObservationList = lambda ob_idx: lambda o: o[ob_idx]['value'] if ob_idx < len(o) and o[ob_idx][
    'value'] != '.' else ''
getQUANDLData = lambda q: q.json()['dataset']['data']


def FREDAPIGET(serieID, apiKey, frequency, limit=FRED_OB_LIMIT, sort_order=FRED_OB_ORD,
               obStart=GLOBAL_VARS.OBSERVATION_START):
    parameters = {
        'series_id': serieID,
        'api_key': apiKey,
        'file_type': 'json',
        'frequency': frequency,
        'observation_start': obStart,
        'limit': limit,
        'sort_order': sort_order
    }
    FREDapiBaseURL = 'https://api.stlouisfed.org/fred/series/observations'

    req = requests.get(FREDapiBaseURL, params=parameters)
    return req


def NBERAPIGET():
    req = requests.get("http://data.nber.org/data/cycles/business_cycle_dates.json")
    return req


def QUANDLAPIGET(serieID, apiKey, obStart=GLOBAL_VARS.OBSERVATION_START, obEnd=False):
    QUANDLapiBaseURL = 'https://www.quandl.com/api/v3/datasets/'

    parameters = {
        'api_key': apiKey,
        'start_date': obStart,
        'order': 'asc'
    }

    if obEnd: parameters['end_date'] = obEnd

    req = requests.get(QUANDLapiBaseURL + serieID, params=parameters)

    return req


def pack_month_string(m):
    m_int = int(m)
    if m_int <= 9:
        return '0' + str(m_int)
    else:
        return str(m_int)


def increment_month_string(m):
    m_int = int(m)
    if m_int <= 8:
        return '0' + str(m_int + 1)
    else:
        return str(m_int + 1)


def increment_month_date(year_month):
    month_string = year_month[5:7]
    if (year_month[5:7] == '12'):
        return str(int(year_month[:4]) + 1) + '-01'
    return year_month[:4] + '-' + increment_month_string(month_string)


def process_consumer_sentiment(QUANDL_req, latest_scraped_values_dict):
    consumer_sentinment_data = getQUANDLData(QUANDL_req)
    d = {cs[0][:7]: cs[1] for cs in consumer_sentinment_data}
    for v in list(latest_scraped_values_dict.keys()):
        if v is not None:
            d[v] = latest_scraped_values_dict[v]

    def get_consumer_sentiment(year_month):
        """Expecting in the form of yyyy-mm """
        if year_month == (str(DATE_TODAY.year) + '-' + pack_month_string(DATE_TODAY.month)) and year_month not in d:
            return ''
        elif year_month not in d:
            return '#NA'
        return d[year_month]

    return get_consumer_sentiment, len(d)


def process_SANDP500():
    s_and_p = yf.Ticker('^GSPC')
    s_data = s_and_p.history(period="max")
    s_data = s_data.Close

    def get_sandp_by_year_month(obs_date):
        if (obs_date == str(DATE_TODAY)[:7] and \
                str(DATE_TODAY)[8:] != str(
                    calendar.monthrange(int(str(DATE_TODAY)[:4]), int(str(DATE_TODAY)[5:7]))[1])): return ''
        try:
            curr_month = s_data[obs_date]
            return curr_month[curr_month.last_valid_index()]
        except KeyError:
            return ''

    return get_sandp_by_year_month


def get_latest_consumer_sentiment_values():
    # Web scraping the latest value of consumer sentiment
    header = {
        "User-Agent": "Monzilla/5.0 (X11; Linux x86_64) AppleWebKit/537.36 (KHTML, like Gecko) Chrome/50.0.2661.75 Safari/537.36"
    }
    latest_consumer_sentiment_date = \
        latest_consumer_sentiment_value = \
        second_latest_consumer_sentiment_date = \
        second_latest_consumer_sentiment_value = None
    try:
        consumer_sentiment_req = requests.get(Y_CHARTS_URL.UMCSENT, headers=header).text
        soup = BeautifulSoup(consumer_sentiment_req, 'lxml')
        data_panel = soup.findAll('div', class_='panel panel-data')
        for d in data_panel:
            if 'Historical Data' in d.text:
                data_table = d.find('table', class_='table').find_all('tr')
                try:
                    latest_consumer_sentiment_date = str(
                        datetime.datetime.strptime(data_table[1].find('td').text, '%B %d, %Y'))[:7]
                    latest_consumer_sentiment_value = str(float(data_table[1].find('td', class_='text-right').text))
                except:
                    latest_consumer_sentiment_date = latest_consumer_sentiment_value = None

                try:
                    second_latest_consumer_sentiment_date = str(
                        datetime.datetime.strptime(data_table[2].find('td').text, '%B %d, %Y'))[:7]
                    second_latest_consumer_sentiment_value = str(
                        float(data_table[2].find('td', class_='text-right').text))
                except:
                    second_latest_consumer_sentiment_date = second_latest_consumer_sentiment_value = None
                break
    except:
        pass
    return {
        latest_consumer_sentiment_date: latest_consumer_sentiment_value,
        second_latest_consumer_sentiment_date: second_latest_consumer_sentiment_value
    }


def process_recession(req):
    recs = req.json()
    retList = []

    for rec in recs:
        if rec["peak"] != "" and int(rec["peak"][:4]) >= int(GLOBAL_VARS.OBSERVATION_START[:4]):
            if rec["trough"] == "":
                rec["trough"] = None
            retList.append([rec["peak"], rec["trough"]])

    return retList


def write_recession_to_database(tableName, RECSdf, engine):
    NBER_recessions_observations = process_recession(NBERAPIGET())
    for obs_idx in range(len(NBER_recessions_observations)):
        rowEntry = pd.Series(NBER_recessions_observations[obs_idx], index=RECSdf.columns)
        RECSdf = RECSdf.append(rowEntry, ignore_index=True)

    RECSdf.to_sql(tableName, con=engine, if_exists='replace', index_label='obsIndex')


def scrape_data():
    nowcastBase.isInDataUpdateState = True

    # Monthly Data
    FEDFUNDS_req = FREDAPIGET(MONTHLY_SERIES_ID.EFFECTIVE_FED_FUND_RATE, GLOBAL_VARS.FRED_API_KEY, FREQUENCY_M)
    U2RATE_req = FREDAPIGET(MONTHLY_SERIES_ID.UNEMPLOYMENT_RATE, GLOBAL_VARS.FRED_API_KEY, FREQUENCY_M)
    CPIAUCSL_req = FREDAPIGET(MONTHLY_SERIES_ID.CONSUMER_PRICE_INDEX_FOR_ALL_URBAN_CONSUMERS, GLOBAL_VARS.FRED_API_KEY,
                              FREQUENCY_M)
    INDPRO_req = FREDAPIGET(MONTHLY_SERIES_ID.INDUSTRIAL_PRODUCTION_INDEX, GLOBAL_VARS.FRED_API_KEY, FREQUENCY_M)
    HOUST_req = FREDAPIGET(MONTHLY_SERIES_ID.HOUSING_STARTS, GLOBAL_VARS.FRED_API_KEY, FREQUENCY_M)

    UMCSENT_QUANDL_req = QUANDLAPIGET(MONTHLY_SERIES_QUANDL_ID.CONSUMER_SENTIMENT, GLOBAL_VARS.QUANDL_API_KEY,
                                      GLOBAL_VARS.OBSERVATION_START)

    # Monthly Spread Data
    BAA_CORP_B_req = FREDAPIGET(MONTHLY_SPREAD_SERIES_ID.BAA_CORP_BOND, GLOBAL_VARS.FRED_API_KEY, FREQUENCY_M)
    AAA_CORP_B_req = FREDAPIGET(MONTHLY_SPREAD_SERIES_ID.AAA_CORP_BOND, GLOBAL_VARS.FRED_API_KEY, FREQUENCY_M)
    TEN_M_R_req = FREDAPIGET(MONTHLY_SPREAD_SERIES_ID.TEN_YEAR_CONST_MATURITY_RATE, GLOBAL_VARS.FRED_API_KEY,
                             FREQUENCY_M)
    ONE_M_R_req = FREDAPIGET(MONTHLY_SPREAD_SERIES_ID.ONE_YEAR_CONST_MATURITY_RATE, GLOBAL_VARS.FRED_API_KEY,
                             FREQUENCY_M)

    # Quarterly Data
    RGDP_req = FREDAPIGET(QUARTERLY_SERIES_ID.RGDP, GLOBAL_VARS.FRED_API_KEY, FREQUENCY_Q)

    FRED_monthly_data = [FEDFUNDS_req, U2RATE_req, CPIAUCSL_req, INDPRO_req, HOUST_req]
    FRED_monthly_spread_data = [BAA_CORP_B_req, AAA_CORP_B_req, TEN_M_R_req, ONE_M_R_req]
    FRED_quarterly_data = [RGDP_req]
    # check whether or not a successful GET call

    FRED_monthly_data_observations = list(map(convertFREDRequestListToObservationJSON, FRED_monthly_data))
    FRED_monthly_spread_observations = list(map(convertFREDRequestListToObservationJSON, FRED_monthly_spread_data))
    FRED_quarterly_data_observations = list(map(convertFREDRequestListToObservationJSON, FRED_quarterly_data))

    engine = create_engine(
        GLOBAL_VARS.URI,
        echo=False)

    Mdf = pd.DataFrame(columns=GLOBAL_VARS.MdfColumnNames)
    MSdf = pd.DataFrame(columns=GLOBAL_VARS.MSdfColumnNames)
    Qdf = pd.DataFrame(columns=GLOBAL_VARS.QdfColumnNames)
    RECSdf = pd.DataFrame(columns=GLOBAL_VARS.RECSdfColumnNames)

    get_consumer_sentiment_by_year_month = process_consumer_sentiment(UMCSENT_QUANDL_req,
                                                                      get_latest_consumer_sentiment_values())
    get_s_and_p_500_by_str_date = process_SANDP500()
    year_month_t = GLOBAL_VARS.OBSERVATION_START[:7]

    for obs_idx in range(
            ((int(str(DATE_TODAY)[:4]) - int(str(GLOBAL_VARS.OBSERVATION_START)[:4])) * 12 + int(
                str(DATE_TODAY)[5:7]))):
        dataRow = ([year_month_t] + list(map(getCurrFREDObservationList(obs_idx), FRED_monthly_data_observations[:1])) +
                   [get_consumer_sentiment_by_year_month[0](year_month_t)] + list(
                    map(getCurrFREDObservationList(obs_idx), FRED_monthly_data_observations[1:])) +
                   [get_s_and_p_500_by_str_date(year_month_t)])
        rowEntry = pd.Series(dataRow, index=Mdf.columns)
        Mdf = Mdf.append(rowEntry, ignore_index=True)
        year_month_t = increment_month_date(year_month_t)

    year_month_t = GLOBAL_VARS.OBSERVATION_START[:7]
    observation_length = max(len(ds) for ds in (FRED_monthly_spread_observations))
    for obs_idx in range(observation_length):
        dataRow = ([year_month_t] + list(map(getCurrFREDObservationList(obs_idx), FRED_monthly_spread_observations)))
        rowEntry = pd.Series(dataRow, index=MSdf.columns)
        MSdf = MSdf.append(rowEntry, ignore_index=True)
        year_month_t = increment_month_date(year_month_t)

    year_quarter = int(GLOBAL_VARS.OBSERVATION_START[:4])
    for obs_idx in range(max(len(ds) for ds in FRED_quarterly_data_observations)):
        dataRow = ([year_quarter] + list(map(getCurrFREDObservationList(obs_idx), FRED_quarterly_data_observations)))
        rowEntry = pd.Series(dataRow, index=Qdf.columns)
        Qdf = Qdf.append(rowEntry, ignore_index=True)
        year_quarter += 0.25

    Mdf.set_index('date').to_sql(GLOBAL_VARS.monthlyDataTableName, con=engine, if_exists='replace')

    MSdf.set_index('date').to_sql(GLOBAL_VARS.monthlySpreadDataTableName, con=engine, if_exists='replace')

    Qdf.set_index('date').to_sql(GLOBAL_VARS.quarterlyDataTableName, con=engine, if_exists='replace')

    write_recession_to_database(GLOBAL_VARS.TEMPORARYrecessionsDataTableName, RECSdf, engine)

    nowcastBase.updateSingletonUpdateTime(engine, DATE_TODAY, GLOBAL_VARS.latestDataUpdateSingletonTableName)

    engine.dispose()

    nowcastBase.isInDataUpdateState = False

    # Temporary tables

    Qdf.set_index('date').to_sql(GLOBAL_VARS.TEMPORARYquarterlyDataTableName, con=engine, if_exists='replace')

    nowcastBase.updateSingletonUpdateTime(engine, DATE_TODAY, GLOBAL_VARS.TEMPORARYlatestDataUpdateSingletonTableName)

    print("population of database successful")


if __name__ == "__main__":
    scrape_data()
