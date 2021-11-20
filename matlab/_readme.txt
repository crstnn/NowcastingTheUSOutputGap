The file RUN_ME.m will estimate the output gap for the U.S. using the MF-BVAR described in Berger, Morley and Wong, forthcoming, Journal of Econometrics (also available at https://ssrn.com/abstract=3586374)

Please refer to the paper for more details and outputgapnow.com for the latest nowcast

%==================================================================================
USER INPUTS
%==================================================================================

The code will prompt you for two inputs before any estimation is done

1. the code will prompt for the latest reading of consumer sentiment the Michigan Survey.
This is because FRED only provides the latest reading of the Michigan Survey with a lag of one month. The latest value can be obtained from http://www.sca.isr.umich.edu. Enter this value at the prompt. Otherwise, if you enter a 0, the code will just treat this quantity as unobserved.

2. The code will prompt you for the sample used for estimating the MF-BVAR parameters.
(a) The default 0 is for up to 2019Q4
(b) Entering 1 will estimate the model up to the latest quarter where all the quarterly and monthly data is complete.
(c) You can also specify any specific quarter you may like, e.g. 2020Q1 etc.

The default is 2019Q4 as this was the sample period used in the JoE paper.
The paper was written in the midst of the COVID crisis where there were many outliers. Estimating the sample to 2019Q4 (and then doing the projections with the parameters estimated to 2019Q4) is one way to address these outliers and is also supported by work by Primiceri and Lenza (2020, How to Estimate a VAR after March 2020).

Note: the estimates may vary just slightly from those in the paper given the FRED data for the S&P 500 Stock Index being a monthly average instead of end-of-the-month. See below for more details on this data issue.

%===========================================================================================
% INSTRUCTIONS TO UPDATE THE DATA
%===========================================================================================

The code has been written so that updating the data using the FRED excel add-in will elicit the read of the U.S. output gap with the latest data.

To update the dataset, please use the FRED excel add-in to update the excel file data_mf_new.xlsx.

(1) Change, and keep consistent the date in the A4 cell of the monthly_data_FRED, spreads and quarterly_data_Fred excel worksheets.
(2) Drag and update columns I and J in the monthly_data_FRED column.
This will update and construct the term spread and BAA-AAA spread by using the data from the spread worksheet which FRED will populate the relevant interest rates.
(3) In the MATLAB script getdata2, change the relevant cells on lines 8 and 9 so that the latest data is read into MATLAB.

S&P 500 Stock Index
Due to an agreement with S&P Dow Jones Indices LLC, FRED only has the last 10 years of the S&P index.
We have therefore hardcoded all the historical data of the S&P 500 in column K of the monthly_data_FRED excel worksheet. You do not have to touch this column. As long as you use FRED to update the spreadsheet using the steps listed above, the code will splice the hardcoded historical S&P 500 index data with the latest update of the S&P 500 index. 

In the paper, we used the S&P 500 index from Yahoo finance which used the end-of-month reading. As we are updating the data from FRED, this code uses the daily averages for the month. This does not cause any noticeable change with the output gap estimate, although you might find estimates differ very slightly relative to the published article.

%========================================================
OUTPUTS
%========================================================

The code will produce three primary outputs.

(1) It will plot the estimated output gap up to the latest quarter where we have a full set of data for the quarter. The plotted output gap is in the variable "gap". Use the yearlab variable to match up with the dates, where 1967.25 is 1967Q2 and 1990.75 is 1990Q4 etc.

(2) The forecast of the monthly variables in the current quarter will also be printed on the screen. If the data has been released, then the actual realization of the monthly data will be printed. These forecasts are based on the inputed conditional/scenario forecast. The reporting of the forecasted monthly data is to provide the user with a tool to cross-check and perhaps input a conditional forecast if these values appear unlikely due to external considerations.

(3) The nowcast of the current quarter output gap as well as the forecast of the output gap in subsequent quarters (based on the inputed conditional/scenario forecast and data released) will be printed on the screen.

%====================================================================================
Conditional/Scenario Forecast
%====================================================================================

The output gap nowcast/forecast is generated using the approach by Waggoner and Zha (1999). Briefly, this is a procedure which will allow you to hardcode a forecast for variables, and let the rest of the system endogenously adjust. The specification of these conditional forecast are somewhere between lines 80-100 of RUN_ME.m. The conditions are to be written into the matrix Hardcoded_forecast.

The specifying of these conditions starts one quarter AFTER we have a full set of data (both all the monthly data and the release of real GDP).

The rows of Hardcoded_forecast represents quarters. So the first row is the first quarter, the second row is the second quarter etc. We have just set 6 quarters as a default as this will also give you a conditional forecast of the output gap 6 quarters into the future.

There are 28 columns. The first 27 represents each month of the monthly variables. So column 1-9 are the first month, 10-18 the second month etc. The final column has real GDP growth. The monthly variables are ordered as per the top of the RUN_ME.m file, but are just listed here as follows:
% 1: FFR        2: term spread   3:  BAA-AAA   4: S&P 500
% 5: sentiment  6: unem          7: inflation  8: IP
9: housing starts

A NaN indicates that no conditional forecast is set, and the Waggoner-Zha algorithm will solve for that forecast. Note that if the whole matrix is made up of NaNs, this is just an unconditional forecast from the VAR.

By default, the code will treat all released monthly variables as hardcoded conditions.

The code will also return a matrix cf, which is the conditional forecast. While we print only the realizations/forecast of the monthly variables in the current quarter, you can use the cf matrix to check for future quarters (this might be useful if you want to know, say, how quickly the unemployment rate is predicted will recover in the next 18 months, or whether you need to specify another conditional forecast to discipline this projection). 

By definition, whatever is specified in the hardcoded_forecast MUST be equal to what is in the cf matrix. The only things that can change are the NaNs in the hardcoded_forecast matrix. If not, please let us know. This is sure sign of an error!

%====================================================================

We have tried our best to ensure that you can update the data, but naturally, there is no way to test run this until more data are released. As such, if the code somehow does not work beyond this quarter/month, do not hesitate to get in touch with us if you need any help.

Please also let us know if there are errors.

If you use the code, please cite the paper:
Berger, Morley and Wong, 2020, "Nowcasting the Output Gap", Journal of Econometrics, forthcoming.

Tino Berger
James Morley
Benjamin Wong

August 2020