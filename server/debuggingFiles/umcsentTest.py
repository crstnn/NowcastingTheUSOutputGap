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


class Y_CHARTS_URL:
    UMCSENT = "https://ycharts.com/indicators/us_consumer_sentiment_index"


def get_latest_consumer_sentiment_values():
    # Web scraping the latest value of consumer sentiment
    header = {
        "User-Agent": "Monzilla/5.0 (X11; Linux x86_64) AppleWebKit/537.36 (KHTML, like Gecko) Chrome/50.0.2661.75 Safari/537.36"
    }
    latest_consumer_sentiment_date = latest_consumer_sentiment_value = second_latest_consumer_sentiment_date = second_latest_consumer_sentiment_value = None
    try:
        consumer_sentiment_req = requests.get(Y_CHARTS_URL.UMCSENT, headers=header).text
        soup = BeautifulSoup(consumer_sentiment_req, 'lxml')
        data_panel = soup.findAll('div', class_='panel panel-data')
        print(soup)
        for d in data_panel:
            if 'Historical Data' in d.text:
                data_table = d.find('table', class_='table').find_all('tr')
                print(data_table)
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


if __name__ == "__main__":
    print(get_latest_consumer_sentiment_values())
