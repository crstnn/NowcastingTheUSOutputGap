function [scenario, e_diff ] = response(y_m,rawdata,drama_factor)
%% Response function to set conditional forecast (see paper)

%%

recession_index = [83-3;157-3;283-3;399-3;492-3]; % refers to recessions in 1973, 1980, 1990, 2001, 2007

for i = 1:60
    for j = 1:5
   adj_term(i,j)     = y_m(recession_index(j)+i,2) - y_m(recession_index(j),2); 
   adj_BAA(i,j)      = y_m(recession_index(j)+i,3) - y_m(recession_index(j),3); 
   adj_SP(i,j)       = y_m(recession_index(j)+i,4) - y_m(recession_index(j),4); 
   adj_sentiment(i,j)= y_m(recession_index(j)+i,5) - y_m(recession_index(j),5);
 %  adj_claims(i,j)   = ((exp(y_m(recession_index(j)+i,6)) - exp(y_m(recession_index(j),6)))  / exp(y_m(recession_index(j),6)))*100;   
   adj_claims(i,j)   = ((y_m(recession_index(j)+i,6) - y_m(recession_index(j),6))  / y_m(recession_index(j),6))*100;   
   adj_empl(i,j)     = y_m(recession_index(j)+i,7) - y_m(recession_index(j),7);   
   adj_unem(i,j)     = y_m(recession_index(j)+i,8) - y_m(recession_index(j),8);  
   adj_infl(i,j)     = y_m(recession_index(j)+i,9) - y_m(recession_index(j),9); 
   adj_ip(i,j)       = y_m(recession_index(j)+i,10) - y_m(recession_index(j),10); 
   adj_housing(i,j)  = (y_m(recession_index(j)+i,11) - y_m(recession_index(j),11) ) ; 
  
    end
end

mean_adjust_term        = mean(adj_term')';
mean_adjust_BAA         = mean(adj_BAA')';
mean_adjust_SP          = mean(adj_SP')';
mean_adjust_sentiment   = mean(adj_sentiment')';
mean_adjust_claims      = mean(adj_claims')';
mean_adjust_empl        = mean(adj_empl')';  
mean_adjust_unem        = mean(adj_unem')';
mean_adjust_infl        = mean(adj_infl')';  
mean_adjust_ip          = mean(adj_ip')';
mean_adjust_hou         = mean(adj_housing')';


%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%
% labor market variables
[M,i] = max(mean_adjust_claims);
claims_peak = [mean_adjust_claims(i) mean_adjust_claims(i+1) mean_adjust_claims(i+2) mean_adjust_claims(i+3)];
e_peak      = [mean_adjust_empl(i,1) mean_adjust_empl(i+1,1) mean_adjust_empl(i+2,1) mean_adjust_empl(i+3,1) ];
u_peak      = [mean_adjust_unem(i,1) mean_adjust_unem(i+1,1) mean_adjust_unem(i+2,1) mean_adjust_unem(i+3,1) ];



%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%

term_may = y_m(638,2); % realized value in May 
term_jun = term_may;

BAA_may = y_m(638,3);
BAA_jun = BAA_may;

SP_may = y_m(638,4);
SP_jun = 0;

sentiment_may = y_m(638,5);
sentiment_jun = y_m(635,5) + mean_adjust_sentiment(4,1); % Feb is business cycle peak


claims_may =  exp(y_m(638,6)); 
claims_jun = (1+drama_factor*claims_peak(1,3)/100)*(y_m(635,6)); % 635 is Feb value

empl_may   = y_m(638,7);
empl_jun   = drama_factor*e_peak(1,3)+y_m(635,7);

unem_may   =  y_m(638,8);
unem_jun   = drama_factor*u_peak(1,3)+y_m(635,8);
 
infl_may = y_m(638,9);
infl_jun = y_m(635,9) + mean_adjust_infl(4,1)*drama_factor; % Feb is business cycle peak
 
ip_may = y_m(638,10);
ip_jun = y_m(635,10) + mean_adjust_ip(4,1)*drama_factor; % Feb is business cycle peak

hou_may = y_m(638,11);
hou_jun = y_m(635,11) + mean_adjust_hou(4,1)*drama_factor; % Feb is business cycle peak

%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%%


e_level_apr = rawdata.m(640,7); 
e_level_may = rawdata.m(641,7);
%e_level_may = e_level_apr + e_level_apr*(empl_may/100);
e_level_jun = e_level_may + e_level_may*(empl_jun/100);

e_diff_apr = e_level_apr - rawdata.m(639,7);
e_diff_may = e_level_may - e_level_apr;
e_diff_jun = e_level_jun - e_level_may;


scenario_lm = [log(claims_may) empl_may unem_may; ...
               (claims_jun) empl_jun unem_jun];
           
e_diff = [e_diff_apr e_diff_may e_diff_jun];     





scenario = NaN(11,2);
scenario(1,:)   = zeros(1,2);
scenario(2,:)   = [term_may term_jun];
scenario(3,:)   = [BAA_may BAA_jun];
scenario(4,:)   = [SP_may SP_jun];
scenario(5,:)   = [sentiment_may sentiment_jun];
scenario(6:8,:) = scenario_lm';
scenario(9,:)   = [infl_may infl_jun];
scenario(10,:)   = [ip_may ip_jun];
scenario(11,:)   = [hou_may hou_jun];




end

%%%%%%%%%%%%




