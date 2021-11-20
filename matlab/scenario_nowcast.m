function [Scenario_gap,cf] = scenario_nowcast(y_mf,Hardcoded_forecast,BVAR_obj,p)
%% Estimates the output gap based on conditional forecast as per Wagganor-Zha
% INPUTS
% y_mf                  the data stacked in the way in our paper (there should be
%                       no NaNs here
% Hardcoded_forecast    The specified conditional forecast
% BVAR_obj              Bunch of BVAR estimates from Bayes MF_BN
% p                     number of lags
% OUTPUTS
% Scenario_gap          The output gap for the whole sample + the
%                       nowcast/forecast period
% cf                    The conditional forecast. Must coincide with
%                       Hardcoded_forecast if the latter is specified.

%%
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

%% Wagganor Zha conditional forecasting starts here

[IRF] = calculate_IRF_FEVD(BVAR_obj.A_post,A0,maxhor-1);

%construct R matrix and r vector. r is the vector of reduced form forecast
%errors. R stacks the IRF to multiply by the structural shocks to give the
%conditions r

%q r and R are the notation as per Wagganor-Zha

%codegen

%; %number of restrictions
q_count = sum(sum(~isnan(Hardcoded_forecast)));
R = zeros(q_count,maxhor*N);
r = zeros(q_count,1);

q = 0;
for jj = 1:size(Hardcoded_forecast,1) %loop over horizon
    for ii = 1:size(Hardcoded_forecast,2)
        if isnan(Hardcoded_forecast(jj,ii)) == 0
            q = q+1; %keep track on constraints
            r(q,1) = diff_hard_coded_unconditional(jj,ii);
            R(q,1:N*jj) = (reshape(fliplr(IRF(ii:N:end,1:jj)),[],1))';            
        end
    end
end

% Solving out structural shocks (orthogonalization does not matter, see
% Wagganor-Zha)
% fun = @(epsilon) epsilon'*epsilon;
% epsilon0 = randn(maxhor*N,1);
% 
% opts = optimoptions('fmincon','Algorithm','sqp');
% Aeq = R;
% beq = r;
% a = [];
% b = [];
% epsilon = fmincon(fun,epsilon0,a,b,Aeq,beq,[],[],[],opts);
epsilon = pinv(R'*R)*R'*r;
ehat = zeros(maxhor, N);

%solve for reduced form shocks
for jj = 1:maxhor
    ehat(jj,:) = (A0*epsilon((jj-1)*N+1:jj*N))'; 
end

% Calculate the demeaned conditional forecast
[conditional_forecasts_demeaned] = conditional_forecast(BVAR_obj.A_post,init_lags,ehat,maxhor);
%Add the mean back to the demeaned forecast
cf = conditional_forecasts_demeaned + repmat(BVAR_obj.mean_vector,maxhor,1);

%% Calculate the Output gap based on the actual data and the conditional
% forecast
Scenario_gap = BN_state_space([y_mf;cf],BVAR_obj.mean_vector,p,BVAR_obj.A_post,size(y_mf,2));
%Convert log deviation to percentage deviation
Scenario_gap = percdev(Scenario_gap);
 
 
end

