import calendar
import datetime
import re
import time
from dataclasses import dataclass

import pandas as pd
import requests
import yfinance as yf
from bs4 import BeautifulSoup

import GLOBAL_VARS
import nowcast_base
from db_utils import create_db_engine
from df_utils import handle_df_nils, merge_dfs
from utils import pack_month, increment_month_date

DATE_TODAY = datetime.datetime.now(datetime.timezone.utc)

FREQUENCY_M = 'm'
FREQUENCY_Q = 'q'
OBSERVATION_START = "1967-01-01"
FRED_OB_LIMIT = 100000
FRED_OB_ORD = 'asc'
REQUEST_TIMEOUT_S = 60
REQUEST_RETRIES = 3


@dataclass
class MonthlySeries:
    EFFECTIVE_FED_FUND_RATE = 'FEDFUNDS'  # FRED
    UNEMPLOYMENT_RATE = 'U2RATE'  # FRED
    CONSUMER_PRICE_INDEX_FOR_ALL_URBAN_CONSUMERS = 'CPIAUCSL'  # FRED
    INDUSTRIAL_PRODUCTION_INDEX = 'INDPRO'  # FRED
    HOUSING_STARTS = 'HOUST'
    S_AND_P_500 = 'SP500'  # FRED
    CONSUMER_SENTIMENT = 'UMCSENT'  # FRED


@dataclass
class QuarterlySeries:
    RGDP = 'GDPC1'  # FRED


@dataclass
class MonthlySpreadSeries:
    BAA_CORP_BOND = 'BAA'  # FRED
    AAA_CORP_BOND = 'AAA'  # FRED
    TEN_YEAR_CONST_MATURITY_RATE = 'DGS10'  # FRED
    ONE_YEAR_CONST_MATURITY_RATE = 'DGS1'  # FRED


@dataclass
class RecessionSeries:
    NBER_RECESSION_INDICATOR = 'USREC'  # FRED, 1 in each month of an NBER-dated recession


@dataclass
class TradingEconomics:
    UMCSENT = "https://tradingeconomics.com/united-states/consumer-confidence"


FRED_req_to_obs_dict = lambda o: o.json()['observations']
get_curr_fred_observation_list = lambda ob_idx: lambda o: o[ob_idx]['value'] if ob_idx < len(o) and o[ob_idx][
    'value'] != '.' else ''


def FREDAPIGET(series_id, api_key, frequency, limit=FRED_OB_LIMIT, sort_order=FRED_OB_ORD,
               obs_start=GLOBAL_VARS.OBSERVATION_START):
    parameters = {
        'series_id': series_id,
        'api_key': api_key,
        'file_type': 'json',
        'frequency': frequency,
        'observation_start': obs_start,
        'limit': limit,
        'sort_order': sort_order
    }
    fred_api_base_url = 'https://api.stlouisfed.org/fred/series/observations'

    req = get_json_with_retries(fred_api_base_url, 'FRED ' + series_id, params=parameters,
                                is_complete=lambda body: 'observations' in body)

    # Every series is lined up month by month from obs_start, so one that starts later would shift
    observations = req.json()['observations']
    first_date = observations[0]['date'] if observations else None
    if first_date != obs_start:
        raise RuntimeError(f"FRED {series_id}: observations start at {first_date}, expected {obs_start}")
    return req


def get_json_with_retries(url, name, params=None, is_complete=lambda body: True):
    """GET a JSON API, retrying with backoff when it times out, is rate limited, has a server
    error or sends back something that isn't the expected JSON. Other client errors (e.g. a bad
    API key) fail at once. Errors never include the URL, as it can hold an API key."""
    problem = None
    for attempt in range(1, REQUEST_RETRIES + 2):
        if attempt > 1:
            print(f"{name}: attempt {attempt - 1} failed ({problem}), retrying")
            time.sleep(2 ** attempt)  # 4, 8, 16s
        try:
            req = requests.get(url, params=params, timeout=REQUEST_TIMEOUT_S)
        except requests.RequestException as e:
            problem = type(e).__name__
            continue
        if 400 <= req.status_code < 500 and req.status_code != 429:
            raise RuntimeError(f"{name}: HTTP {req.status_code}: {req.text[:200]}")
        try:
            if req.ok and is_complete(req.json()):
                return req
        except ValueError:  # not JSON
            pass
        problem = f"HTTP {req.status_code}: {req.text[:200]!r}"
    raise RuntimeError(f"{name}: no valid response after {REQUEST_RETRIES} retries, last was {problem}")


def process_consumer_sentiment(historical_values_req, latest_scraped_values_dict):
    consumer_sentiment_data = FRED_req_to_obs_dict(historical_values_req)
    d = {cs['date'][:7]: cs['value'] for idx, cs in enumerate(consumer_sentiment_data)}
    for v in list(latest_scraped_values_dict.keys()):
        if v is not None:
            d[v] = latest_scraped_values_dict[v]

    def get_consumer_sentiment(year_month):
        """Expecting in the form of yyyy-mm """
        if year_month == (str(DATE_TODAY.year) + '-' + pack_month(DATE_TODAY.month)) and year_month not in d:
            return ''
        elif year_month not in d:
            return '#NA'
        return d[year_month]

    return get_consumer_sentiment, len(d)


def get_s_and_p_500_closes():
    """Yahoo can rate limit or send back nothing, and an empty history would blank the stored
    series, so retry with backoff and then fail rather than return partial data."""
    problem = None
    for attempt in range(1, REQUEST_RETRIES + 2):
        if attempt > 1:
            print(f"S&P 500: attempt {attempt - 1} failed ({problem}), retrying")
            time.sleep(2 ** attempt)  # 4, 8, 16s
        try:
            history = yf.Ticker('^GSPC').history(period="max", timeout=REQUEST_TIMEOUT_S)
            closes = history.get('Close', pd.Series(dtype=float)).dropna()
        except Exception as e:  # yfinance raises its own errors as well as requests'
            problem = type(e).__name__
            continue
        if not closes.empty and str(closes.index.min())[:10] <= GLOBAL_VARS.OBSERVATION_START:
            return closes
        problem = 'no data' if closes.empty else f'history only from {str(closes.index.min())[:10]}'
    raise RuntimeError(f"S&P 500: no complete history from Yahoo after {REQUEST_RETRIES} retries, last was {problem}")


def process_S_AND_P_500():
    s_data = get_s_and_p_500_closes()

    def get_sandp_by_year_month(obs_date):
        if (obs_date == str(DATE_TODAY)[:7] and str(DATE_TODAY)[8:] != str(
                calendar.monthrange(int(str(DATE_TODAY)[:4]), int(str(DATE_TODAY)[5:7]))[1])):
            return ''
        try:
            curr_month = s_data[obs_date]
            return curr_month[curr_month.last_valid_index()]
        except KeyError:
            return ''

    return get_sandp_by_year_month


TRADING_ECONOMICS_HEADER_SETS = [
    {
        "User-Agent": "Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36 (KHTML, like Gecko) Chrome/128.0.0.0 Safari/537.36",
        "Accept": "text/html,application/xhtml+xml,application/xml;q=0.9,image/avif,image/webp,*/*;q=0.8",
        "Accept-Language": "en-US,en;q=0.9",
        "Cache-Control": "no-cache",
        "Pragma": "no-cache",
        "Upgrade-Insecure-Requests": "1",
    },
    {
        "User-Agent": "Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36 (KHTML, like Gecko) Chrome/128.0.0.0 Safari/537.36",
        "Accept": "text/html,application/xhtml+xml,application/xml;q=0.9,image/avif,image/webp,*/*;q=0.8",
        "Accept-Language": "en-US,en;q=0.9",
        "Referer": "https://www.google.com/",
        "Cache-Control": "no-cache",
        "Pragma": "no-cache",
        "Upgrade-Insecure-Requests": "1",
    },
]


def _fetch_trading_economics_consumer_sentiment_html():
    last_html = ''
    for headers in TRADING_ECONOMICS_HEADER_SETS:
        try:
            response = requests.get(TradingEconomics.UMCSENT, headers=headers, timeout=30)
            last_html = response.text
            if 'data-id=' in last_html and 'id="actual"' in last_html:
                return last_html
        except:
            pass
    return last_html


def _parse_trading_economics_consumer_sentiment_rows(html):
    soup = BeautifulSoup(html, 'lxml')
    data_table = soup.find('table', class_='table')
    row_fragments = []

    if data_table is not None:
        row_fragments = [str(row) for row in data_table.find_all('tr') if row.get('data-id')]

    if len(row_fragments) < 2:
        row_fragments = re.findall(r'<tr[^>]*data-id="[^"]+"[^>]*>.*?</tr>', html, flags=re.S | re.I)

    def _parse_row(row_html):
        try:
            row = BeautifulSoup(row_html, 'lxml').find('tr')
            if row is None:
                return None, None

            cells = row.find_all('td')
            if len(cells) < 5:
                return None, None

            date_text = cells[0].get_text(strip=True)
            actual_cell = row.find('td', id='actual') or cells[4]
            actual_text = actual_cell.get_text(strip=True).replace(',', '')
            if not date_text or not actual_text:
                return None, None

            return datetime.datetime.strptime(date_text, '%Y-%m-%d').strftime('%Y-%m'), str(float(actual_text))
        except:
            return None, None

    parsed_rows = []
    for row_html in row_fragments[:2]:
        parsed = _parse_row(row_html)
        if parsed[0] is not None and parsed[1] is not None:
            parsed_rows.append(parsed)

    return parsed_rows


def get_latest_consumer_sentiment_values():
    # Web scraping the latest value of consumer sentiment from TradingEconomics
    latest_consumer_sentiment_date = \
        latest_consumer_sentiment_value = \
        second_latest_consumer_sentiment_date = \
        second_latest_consumer_sentiment_value = None
    try:
        consumer_sentiment_html = _fetch_trading_economics_consumer_sentiment_html()
        parsed_rows = _parse_trading_economics_consumer_sentiment_rows(consumer_sentiment_html)
        if len(parsed_rows) > 0:
            latest_consumer_sentiment_date, latest_consumer_sentiment_value = parsed_rows[0]
        if len(parsed_rows) > 1:
            second_latest_consumer_sentiment_date, second_latest_consumer_sentiment_value = parsed_rows[1]
    except:
        pass
    return {
        latest_consumer_sentiment_date: latest_consumer_sentiment_value,
        second_latest_consumer_sentiment_date: second_latest_consumer_sentiment_value
    }


def previous_month(date):
    year, month = int(date[:4]), int(date[5:7])
    year, month = (year - 1, 12) if month == 1 else (year, month - 1)
    return f'{year}-{pack_month(month)}-01'


def process_recession(observations):
    """Turns USREC's monthly flags into [peak, trough] dates. USREC is 1 from the month after
    the NBER peak through the trough, so a run of 1s starting in month m peaked in month m-1.
    The trough is None while a recession is still ongoing."""
    recessions, start, prev_date = [], None, None
    for ob in observations:
        if ob['value'] == '1' and start is None:
            start = ob['date']
        elif ob['value'] == '0' and start is not None:
            recessions.append([previous_month(start), prev_date])
            start = None
        prev_date = ob['date']
    if start is not None:
        recessions.append([previous_month(start), None])

    return [r for r in recessions if int(r[0][:4]) >= int(GLOBAL_VARS.OBSERVATION_START[:4])]


def write_recession_to_database(tableName, engine):
    usrec_req = FREDAPIGET(RecessionSeries.NBER_RECESSION_INDICATOR, GLOBAL_VARS.FRED_API_KEY, FREQUENCY_M)
    NBER_recessions_observations = process_recession(FRED_req_to_obs_dict(usrec_req))
    recessions = []
    for _, obs in enumerate(NBER_recessions_observations):
        recessions.append(obs)
    recessions_df = pd.DataFrame(recessions, columns=GLOBAL_VARS.recs_df_column_names)

    recessions_df.to_sql(tableName, con=engine, if_exists='replace', index_label='index')
    print("populated recessions DB table successfully")

    return recessions_df


def scrape_data(engine):
    """Returns whether TradingEconomics had the latest consumer sentiment"""
    if not GLOBAL_VARS.FRED_API_KEY:
        raise RuntimeError('FRED_API_KEY is not set: on Heroku run `heroku config:set FRED_API_KEY=...`, '
                           'locally put it in a .env file')

    # Monthly Data
    FEDFUNDS_req = FREDAPIGET(MonthlySeries.EFFECTIVE_FED_FUND_RATE, GLOBAL_VARS.FRED_API_KEY, FREQUENCY_M)
    U2RATE_req = FREDAPIGET(MonthlySeries.UNEMPLOYMENT_RATE, GLOBAL_VARS.FRED_API_KEY, FREQUENCY_M)
    CPIAUCSL_req = FREDAPIGET(MonthlySeries.CONSUMER_PRICE_INDEX_FOR_ALL_URBAN_CONSUMERS, GLOBAL_VARS.FRED_API_KEY,
                              FREQUENCY_M)
    INDPRO_req = FREDAPIGET(MonthlySeries.INDUSTRIAL_PRODUCTION_INDEX, GLOBAL_VARS.FRED_API_KEY, FREQUENCY_M)
    HOUST_req = FREDAPIGET(MonthlySeries.HOUSING_STARTS, GLOBAL_VARS.FRED_API_KEY, FREQUENCY_M)

    UMCSENT_req = FREDAPIGET(MonthlySeries.CONSUMER_SENTIMENT, GLOBAL_VARS.FRED_API_KEY, FREQUENCY_M)

    # Monthly Spread Data
    BAA_CORP_B_req = FREDAPIGET(MonthlySpreadSeries.BAA_CORP_BOND, GLOBAL_VARS.FRED_API_KEY, FREQUENCY_M)
    AAA_CORP_B_req = FREDAPIGET(MonthlySpreadSeries.AAA_CORP_BOND, GLOBAL_VARS.FRED_API_KEY, FREQUENCY_M)
    TEN_M_R_req = FREDAPIGET(MonthlySpreadSeries.TEN_YEAR_CONST_MATURITY_RATE, GLOBAL_VARS.FRED_API_KEY,
                             FREQUENCY_M)
    ONE_M_R_req = FREDAPIGET(MonthlySpreadSeries.ONE_YEAR_CONST_MATURITY_RATE, GLOBAL_VARS.FRED_API_KEY,
                             FREQUENCY_M)

    # Quarterly Data
    RGDP_req = FREDAPIGET(QuarterlySeries.RGDP, GLOBAL_VARS.FRED_API_KEY, FREQUENCY_Q)

    FRED_monthly_data = [FEDFUNDS_req, U2RATE_req, CPIAUCSL_req, INDPRO_req, HOUST_req]
    FRED_monthly_spread_data = [BAA_CORP_B_req, AAA_CORP_B_req, TEN_M_R_req, ONE_M_R_req]
    FRED_quarterly_data = [RGDP_req]
    # check whether a successful GET call

    FRED_monthly_data_observations = list(map(FRED_req_to_obs_dict, FRED_monthly_data))
    FRED_monthly_spread_observations = list(map(FRED_req_to_obs_dict, FRED_monthly_spread_data))
    FRED_quarterly_data_observations = list(map(FRED_req_to_obs_dict, FRED_quarterly_data))

    latest_consumer_sentiment = get_latest_consumer_sentiment_values()
    get_consumer_sentiment_by_year_month = process_consumer_sentiment(UMCSENT_req, latest_consumer_sentiment)
    get_s_and_p_500_by_str_date = process_S_AND_P_500()
    year_month_t = GLOBAL_VARS.OBSERVATION_START[:7]

    monthly_data = []
    for obs_idx in range(
            ((int(str(DATE_TODAY)[:4]) - int(str(GLOBAL_VARS.OBSERVATION_START)[:4])) * 12 + int(
                str(DATE_TODAY)[5:7]))):
        data_row = ([year_month_t] + list(
            map(get_curr_fred_observation_list(obs_idx), FRED_monthly_data_observations[:1])) +
                    [get_consumer_sentiment_by_year_month[0](year_month_t)] + list(
                    map(get_curr_fred_observation_list(obs_idx), FRED_monthly_data_observations[1:])) +
                    [get_s_and_p_500_by_str_date(year_month_t)])
        monthly_data.append(data_row)
        year_month_t = increment_month_date(year_month_t)

    latest_monthly_df = handle_df_nils(
        pd.DataFrame(monthly_data, columns=GLOBAL_VARS.m_df_column_names).set_index(GLOBAL_VARS.DATE_INDEX))

    monthly_spread_data = []
    year_month_t = GLOBAL_VARS.OBSERVATION_START[:7]
    observation_length = max(len(ds) for ds in FRED_monthly_spread_observations)
    for obs_idx in range(observation_length):
        data_row = ([year_month_t] + list(
            map(get_curr_fred_observation_list(obs_idx), FRED_monthly_spread_observations)))
        monthly_spread_data.append(data_row)
        year_month_t = increment_month_date(year_month_t)

    latest_monthly_spread_df = handle_df_nils(
        pd.DataFrame(monthly_spread_data, columns=GLOBAL_VARS.m_s_df_column_names).set_index(
            GLOBAL_VARS.DATE_INDEX))

    quarterly_spread_data = []
    year_quarter = int(GLOBAL_VARS.OBSERVATION_START[:4])
    for obs_idx in range(max(len(ds) for ds in FRED_quarterly_data_observations)):
        data_row = ([year_quarter] + list(
            map(get_curr_fred_observation_list(obs_idx), FRED_quarterly_data_observations)))
        quarterly_spread_data.append(data_row)
        year_quarter += 0.25

    latest_quarterly_df = handle_df_nils(
        pd.DataFrame(quarterly_spread_data, columns=GLOBAL_VARS.q_df_column_names).set_index(GLOBAL_VARS.DATE_INDEX))

    db_monthly_df = handle_df_nils(
        pd.read_sql(GLOBAL_VARS.monthly_table_name, con=engine, index_col=GLOBAL_VARS.DATE_INDEX, coerce_float=True))
    db_monthly_spread_df = handle_df_nils(
        pd.read_sql(GLOBAL_VARS.monthly_spread_table_name, con=engine, index_col=GLOBAL_VARS.DATE_INDEX,
                    coerce_float=True))
    db_quarterly_df = handle_df_nils(
        pd.read_sql(GLOBAL_VARS.quarterly_table_name, con=engine, index_col=GLOBAL_VARS.DATE_INDEX, coerce_float=True))

    monthly_df = merge_dfs(db_monthly_df, latest_monthly_df)
    # Hardcoded values (interpolated) given missing FRED data
    monthly_df["U2RATE"]["2025-10"] = 2.1
    monthly_df["CPIAUCSL"]["2025-10"] = 324.654

    monthly_spread_df = merge_dfs(db_monthly_spread_df, latest_monthly_spread_df)
    quarterly_df = merge_dfs(db_quarterly_df, latest_quarterly_df)

    monthly_df.to_sql(GLOBAL_VARS.monthly_table_name, con=engine, if_exists='replace')
    print("populated monthly DB table successfully")
    monthly_spread_df.to_sql(GLOBAL_VARS.monthly_spread_table_name, con=engine, if_exists='replace')
    print("populated monthly spread DB table successfully")
    quarterly_df.to_sql(GLOBAL_VARS.quarterly_table_name, con=engine, if_exists='replace')
    print("populated quarterly DB table successfully")
    write_recession_to_database(GLOBAL_VARS.recessions_table_name, engine)

    nowcast_base.update_singleton_update_time(engine, DATE_TODAY, GLOBAL_VARS.latest_data_update_singleton_table_name)

    print("population of input data to database was successful")
    return any(value is not None for value in latest_consumer_sentiment.values())


if __name__ == "__main__":
    engine = create_db_engine()
    scrape_data(engine)
    engine.dispose()
