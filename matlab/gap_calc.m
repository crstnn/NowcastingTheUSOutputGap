function ret_val = gap_calc(GDPC1,FEDFUNDS,UMCSENT,U2RATE,CPIAUCSL,INDPRO,HOUST,SP500,BAA,AAA,DGS10,DGS1)
    
    % select monthly indicators to include
    % 1: FFR        2: term spread   3:  BAA-AAA   4: S&P 500
    % 5: sentiment  6: unem          7: inflation  8: IP
    % 9: housing 

    %This is just to track the date
    yearlab = [1967.25:0.25:2025]';


    [y_mf, nHF, nLF, rawdata] = getdata2(GDPC1,FEDFUNDS,UMCSENT,U2RATE,CPIAUCSL,INDPRO,HOUST,SP500,BAA,AAA,DGS10,DGS1);
    p=4;

    %ind_end_estimation = max(find(sum(isfinite(y_mf),2)==size(y_mf,2)));
    
    %check for first non
    ind_end_estimation = min(find(sum(isnan(y_mf),2)>0)-1);
    
    
    %ind_end_estimation = 211;
    
     %% Estimate MF VAR
     
     % Set up other things here
     % warning('off', 'MATLAB:illConditionedMatrix');
     % Optimization options and starting value for lambda
     options.optimisation = optimset('Display','off','TolX',1e-8); 


    lambda0 = 1;
    % lambda_MF = fminsearch(@(lambda0) Bayes_MF_BN_oos_RMSE(y_mf(1:ind_end_estimation,:),p,lambda0,nHF,nLF,size(y_mf,2)),0,options.optimisation);
    % temporary: set fixed lambda due to incorrect model results
    lambda_MF = 0.06;  
    % We are just using this for the BVAR estimates
    [~,BVAR_obj] = Bayes_MF_BN(y_mf(1:ind_end_estimation,:),p,lambda_MF,nHF,nLF,size(y_mf,2));
    
    %% Produce Output Gap up till latest quarter with full information

    %Find quarter where data is complete
    index_completed_quarter = max(find(sum(isfinite(y_mf),2)==size(y_mf,2)));

    gap = BN_state_space(y_mf(1:index_completed_quarter,:),BVAR_obj.mean_vector,p,BVAR_obj.A_post,size(y_mf,2));
    %Convert log deviation to percentage deviation
    gap = percdev(gap);

    
    % I have put 6 quarters of nowcast/forecast. Feel free to change this
    Hardcoded_forecast = NaN(6,size(y_mf,2));
    % Put whatever realized monthly data into the first row
    realized_data = y_mf(index_completed_quarter+1:end,:);
    realized_rows = size(realized_data,1);
    Hardcoded_forecast(1:realized_rows,1:end) = realized_data;


    %%
    % Nowcast or Forecast the Gap
    [Scenario_gap,cf] = scenario_nowcast(y_mf(1:index_completed_quarter,:),Hardcoded_forecast,BVAR_obj,p);

    %%

    % report_current_quarter_forecast(rawdata,cf,yearlab,index_completed_quarter)

    % Reporting the nowcast/forecast output gap
    % forecast_hor = size(Scenario_gap,1)-size(gap,1);
    %Quarter = convert_quarter(yearlab(index_completed_quarter+1:index_completed_quarter+forecast_hor));
    Nowcast_or_Forecast_Gap = Scenario_gap(index_completed_quarter+1:end);
    % Display the output gap forecast or nowcast
    %Output_gap_forecast_or_nowcast = table(Quarter,Nowcast_or_Forecast_Gap);

    
    ret_val = [gap; Nowcast_or_Forecast_Gap];
 
end
