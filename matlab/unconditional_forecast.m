function [forecasts] = unconditional_forecast(phi,init,hor)
% Calculates unconditional of VAR by iterating
% phi       VAR coefficients (without constant)
% X         Initial conditions
% hor       The number of step ahead forecast
% stack X where the column is each variable, the first lag in first row, second
% lag second row etc
% 


M = size(phi,2);
p = size(phi,1)/M;

forecasts = NaN(hor,M);

F = [phi';eye(M*(p-1)) zeros(M*(p-1),M)];

X = reshape(init',[],1);


for jj = 1:hor
    temp_forecast = F*X;
    forecasts(jj,:) = temp_forecast(1:M,:);
    
    X = [forecasts(jj,:)';X(1:end-M)];
end






end

