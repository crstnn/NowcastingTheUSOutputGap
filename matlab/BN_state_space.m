function [Scenario_gap] = BN_state_space(y,y_mean,p,A_post,target_var)
% Benjamin Wong
% Monash University
% Calculates BN decomposition using Morley (2002)
%
%y              data
%y_mean         vector of mean for the variables (as we work with demened)
%p              lags
%target_var     position of the target variable to do the decomposition
%A_post         The VAR coefficients
%
% stack all the high frequency variables first, then low frequency ones
% later
%
% OUTPUT
%Scenario_gap      

%%
[T N] = size(y);

%demean
y = y - repmat(y_mean,T,1);

%backcast data
y = [zeros(p,N);y];


%Create Data Matrices
Y = y(p+1:end,:);     %Cut Away first p lags (the backcasted stuff)
X = [];

for i = 1:p
    Z = y(p+1-i:end-i,:);
    X = [X Z];
end

%% BN Decomposition Starts here
%Add current period in to incoporate current information set to do BN decomposition
Z = X;
X = [X(2:end,:);
    Y(end,:) X(end,1:end-N)];

F = [A_post';
     eye(N*(p-1)) zeros(N*(p-1),N)];

H = [eye(N);zeros((p-1)*N,N)];        
        
bigeye = eye(N*p);

FinvIminusF = -F*((bigeye-F)\eye(N*p));
BN_cycle = FinvIminusF*X';
BN_cycle = BN_cycle(1:N,:)';

Scenario_gap = BN_cycle(:,target_var);




end

