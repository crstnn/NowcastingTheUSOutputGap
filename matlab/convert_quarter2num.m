function yearlab = convert_quarter2num(string)
%Converts a string (e.g. 2020Q1) to the year label e.g. 2020Q1 to 2020,
%2020Q2 to 2020.25 etc

yearlab = str2double(string(1:4));


if strcmp(string(5:6),'Q2') == 1
    yearlab = yearlab+0.25;
elseif strcmp(string(5:6),'Q3') == 1
    yearlab = yearlab+0.5;
elseif strcmp(string(5:6),'Q4') == 1
    yearlab = yearlab+0.75;
end

end

