function [MF_BN_cycle,BVAR_obj] = Bayes_MF_BN(y_mf,p,lambda,nHF,nLF,target_var)
% Benjamin Wong
% Monash University
% Feb 2020
% Estimates a Mixed Frequency Bayesian VAR, does Multivariate Beveridge Nelson Decomposition by demeaning, then
% backcasting, and then does sequential monthly updates
% If you want to impose another mean (like zero or a structural break), do
% this before you feed the variables into the function
%
%
%y              vector(s) of variables
%p              lags
%lambda         degree of shrinkage
%nHF            number of high frequency variables (stack them in order of
%               the month, otherwise the updating does not make sense i.e. X1(M1) X2(M1)...XN(M1) X1(M2)...etc)
%nLF            number of low frequency variables
%target_var     position of the target variable to do the decomposition
%
% stack all the high frequency variables first, then low frequency ones
% later
%
% OUTPUT
%   MF_BN_cycle       Output Gap
%. BVAR_obj           Stores all the objects from estimating the BVAR like coefficients etc

%% Preliminaries
y = y_mf;
[T N] = size(y);

mean_hf = zeros(1, nHF);

for jj = 1:nHF

    mean_hf(1,jj) = mean(reshape(y_mf(:,jj:nHF:3*nHF),[],1));

end

mean_y = [repmat(mean_hf,1,3) mean(y_mf(:,3*nHF+1:end))];

%demean
y = y - repmat(mean_y,T,1);


BVAR_obj.mean_vector = mean_y;


%backcast data
y = [zeros(p,N);y];

K = p*N;        %number of parameters per equation



 %% Prior on convariance matrix
Stack_AR_coeff = zeros(p,N);

%This is the prior on the covariance matrix
covar_mat_sig2 =  zeros(N,1);
small_sig2 =  zeros(N,1);

for jj = 1:nHF
    y_m_stacked = reshape(y(:,jj:nHF:nHF*3)',[],1);
    [~,~,~,~,Xlags] = olsvar(y_m_stacked,p*3);
    
    for ii = 1:3
        coeff = inv(Xlags(1:end-ii+1,:)'*Xlags(1:end-ii+1,:))*Xlags(1:end-ii+1,:)'*y_m_stacked(12+ii:end);
        resid = y_m_stacked(12+ii:end) - Xlags(1:end-ii+1,:)*coeff;
        covar_mat_sig2((ii-1)*nHF+jj) = var(resid);
  
    end
end

small_sig2(1:3*nHF) = repmat(covar_mat_sig2(1:nHF),3,1);

for jj = nHF*3+1:N
    [~,covar_mat_sig2(jj,1),~,~,~] = olsvar(y(:,jj),p);
    small_sig2(jj) =  covar_mat_sig2(jj,1);

end
 
 


%Create Data Matrices
Y = y(p+1:end,:);     %Cut Away first p lags (the backcasted stuff)
X = [];

for i = 1:p
    Z = y(p+1-i:end-i,:);
    X = [X Z];
end

%% Set up dummy observations


Y_d = [zeros(N*p,N);
    diag(sqrt(covar_mat_sig2))];

for i = 1:p
    Y_d((i-1)*N+1:i*N,:) = diag(Stack_AR_coeff(i,:)'.*repmat(i,N,1).*sqrt(small_sig2))/lambda;
end

X_d = [kron(diag(1:p),diag(sqrt(small_sig2)/lambda));
    zeros(N,K)];

%% Do Least Squares to get posterior
Y_star = [Y;Y_d]; X_star = [X; X_d];

%Get VAR coefficients
A_post = (X_star'*X_star)\(X_star'*Y_star);

%Get BVAR residuals and calcuate posterior covariance matrix
U = Y-X*A_post;
U_star = Y_star-X_star*A_post;
SIGMA = (U_star'*U_star)/(size(Y_star,1)-size(A_post,1));

%% Pack BVAR estimates here so we can do conditional forecast/scenario etc
BVAR_obj.A_post = A_post;
BVAR_obj.SIGMA = SIGMA;
BVAR_obj.resid = U;
BVAR_obj.y = y;
BVAR_obj.X = X;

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

MF_BN_cycle = BN_cycle(:,target_var);

MF_BN_cycle = percdev(MF_BN_cycle);


end