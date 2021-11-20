function quarters_string = convert_quarter(quarters)
%% This function just converts the quarter of the forecast in a form that an intelligible human being will understand
% i.e. 2019.25 is 2019Q2

numq = max(size(quarters));

quarters_string = cell(numq,1);
 

for jj = 1:numq
    
    if mod(quarters(jj),1) == 0
        quarters_string{jj,1} = [doubleToString((floor(quarters(jj)))) 'Q1'];
    elseif mod(quarters(jj),1) == 0.25
        quarters_string{jj,1} = [doubleToString((floor(quarters(jj)))) 'Q2'];
    elseif mod(quarters(jj),1) == 0.5
        quarters_string{jj,1} = [doubleToString((floor(quarters(jj)))) 'Q3'];
    elseif mod(quarters(jj),1) == 0.75
        quarters_string{jj,1} = [doubleToString((floor(quarters(jj)))) 'Q4'];
    end

    
end


end

function string = doubleToString(n)
    string = '';
    while n > 0
        d = mod(n,10);
        n = (n-d)/10;
        string = [char(48+d), string];
        
    end
    if isempty(string)
        string ='0';
    end
end
