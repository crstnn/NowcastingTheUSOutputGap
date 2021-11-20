function [ xperc ] = percdev(xx)
%% Convert log deviation to percentage deviation

xperc=100*(exp(xx/100)-1);


end

