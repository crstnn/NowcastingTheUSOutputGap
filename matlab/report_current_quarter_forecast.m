function report_current_quarter_forecast(rawdata,cf,yearlab,index_completed_quarter)
    % The following is just to report the current quarter's realization or
    % forecast of the monthly variables. The transformation is just to make it
    % easy to read these forecast i.e. we report the FFR in levels even though
    % it is differenced in the model

    Monthly_Indicator = {'FFR (level)';'S&P 500';'term spread';'BAA-AAA';'Consumer Sentiment';'Unemployment rate (%)';'Monthly CPI Inflation (%)';'IP growth (%)';'Housing starts growth (%)'};

    %Stack the current quarter forecast or data
    Current_quarter_forecasts = reshape(cf(1,1:end-1)',9,3);

    %Get the index of the last quarter of the last month so we can sometimes
    %report the levels
    ind = size(rawdata,1)-mod(size(rawdata,1),3);
    Last_quarter_last_month = rawdata(ind,:)';

    Current_quarter_forecasts = [Last_quarter_last_month Current_quarter_forecasts];

    %Add the FFR back to level
    Current_quarter_forecasts(1,:)= cumsum(Current_quarter_forecasts(1,:));

    Current_quarter_forecasts(:,1) = [];

    if mod(yearlab(index_completed_quarter+1),1)==0
        Jan = Current_quarter_forecasts(:,1); Feb = Current_quarter_forecasts(:,2); Mar = Current_quarter_forecasts(:,3);
        Current_quarter_forecast_or_data = table(Monthly_Indicator,Jan,Feb,Mar,'VariableNames',{'Monthly_Indicator','Jan','Feb','Mar'});
    elseif mod(yearlab(index_completed_quarter+1),1)==0.25
        Apr = Current_quarter_forecasts(:,1); May = Current_quarter_forecasts(:,2); Jun = Current_quarter_forecasts(:,3);
        Current_quarter_forecast_or_data = table(Monthly_Indicator,Apr,May,Jun,'VariableNames',{'Monthly_Indicator','Apr','May','Jun'});
    elseif mod(yearlab(index_completed_quarter+1),1)==0.5
        Jul = Current_quarter_forecasts(:,1); Aug = Current_quarter_forecasts(:,2); Sept = Current_quarter_forecasts(:,3);
        Current_quarter_forecast_or_data = table(Monthly_Indicator,Jul,Aug,Sept,'VariableNames',{'Monthly_Indicator','Jul','Aug','Sept'});
    elseif mod(yearlab(index_completed_quarter+1),1)==0.75
        Oct = Current_quarter_forecasts(:,1); Nov = Current_quarter_forecasts(:,2); Dec = Current_quarter_forecasts(:,3);
        Current_quarter_forecast_or_data = table(Monthly_Indicator,Oct,Nov,Dec,'VariableNames',{'Monthly_Indicator','Oct','Nov','Dec'});
    end
end





