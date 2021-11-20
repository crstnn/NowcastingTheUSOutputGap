function ret = test_func_two(q, m1Var1, m1Var2, m1Var3, m1Var4, m1Var5, m1Var6, m1Var7, m2Var1, m2Var2, m2Var3, m2Var4)

    [y_mf, nHF, nLF, rawdata] = getdata2(q,m1Var1,m1Var2,m1Var3,m1Var4,m1Var5,m1Var6,m1Var7,m2Var1,m2Var2,m2Var3,m2Var4);
    p=4;
    
    
    ind_end_estimation = 211;
    options.optimisation = optimset('Display','off','TolX',1e-8); 


    lambda0 = 1;
    lambda_MF = fminsearch(@(lambda0) Bayes_MF_BN_oos_RMSE(y_mf(1:ind_end_estimation,:),p,lambda0,nHF,nLF,size(y_mf,2)),0,options.optimisation);  
    [~,BVAR_obj] = Bayes_MF_BN(y_mf(1:ind_end_estimation,:),p,lambda_MF,nHF,nLF,size(y_mf,2));
    index_completed_quarter = max(find(sum(isfinite(y_mf),2)==size(y_mf,2)));
    
    
    gap = BN_state_space(y_mf(1:index_completed_quarter,:),BVAR_obj.mean_vector,p,BVAR_obj.A_post,size(y_mf,2));
    %Convert log deviation to percentage deviation    
    gap = percdev(gap);
    
    Hardcoded_forecast = NaN(6,size(y_mf,2));
    % Put whatever realized monthly data into the first row
    realized_data = y_mf(index_completed_quarter+1:end,:);
    realized_rows = size(realized_data,1);
    Hardcoded_forecast(1:realized_rows,1:end) = realized_data;

    %ret = [realized_data(:,1)];
    
    %[Scenario_gap,cf] = scenario_nowcast(y_mf(1:index_completed_quarter,:),Hardcoded_forecast,BVAR_obj,p);
    %Nowcast_or_Forecast_Gap = Scenario_gap(index_completed_quarter+1:end);
    
    A0 = chol(BVAR_obj.SIGMA,'lower');
    N = size(y_mf,2);

    maxhor = size(Hardcoded_forecast,1); %max ahead forecasts/nowcast

    %Demean the initial conditions
    init_lags = y_mf(end:-1:end-p+1,:) - repmat(BVAR_obj.mean_vector,4,1);

    % Generate a (demeaned) unconditional forecast from the VAR
    [unconditional_forecasts] = unconditional_forecast(BVAR_obj.A_post,init_lags,maxhor);

    %Demean the hardcoded forecasts
    Hardcoded_forecast = Hardcoded_forecast - repmat(BVAR_obj.mean_vector,maxhor,1);

    % Calculate the difference between the hardcoded forecast and the
    % unconditional forecast to work out what needs to be accounted for by
    % shocks
    diff_hard_coded_unconditional = Hardcoded_forecast-unconditional_forecasts;
    
    [IRF] = calculate_IRF_FEVD(BVAR_obj.A_post,A0,maxhor-1);
    
%     q_count = sum(sum(~isnan(Hardcoded_forecast)));
%     R = zeros(q_count,maxhor*N);
%     r = zeros(q_count,1);
%     %r = [];
%     
%     q = 0;
%     for jj = 1:size(Hardcoded_forecast,1) %loop over horizon
%         for ii = 1:size(Hardcoded_forecast,2)
%             if ~isnan(Hardcoded_forecast(jj,ii))
%                 q = q+1; %keep track on constraints
%                 r(q,1) = diff_hard_coded_unconditional(jj,ii);
%                 %R(q,1:N*jj) = (reshape(fliplr(IRF(ii:N:end,1:jj)),[],1))';            
%             end
%         end
%     end
    
 %   ret = [size(R,1); q_count; maxhor*N; size(R,2); size(Hardcoded_forecast, 1); size(Hardcoded_forecast, 2);];
 
 ret = [diff_hard_coded_unconditional];
    
end

