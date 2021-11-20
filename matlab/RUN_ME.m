
websave('quarterly_data.csv', "https://nowcasting-the-us-output-gap.herokuapp.com/time-series-data/quarterly/?type=csv") 
websave('monthly_data.csv', "https://nowcasting-the-us-output-gap.herokuapp.com/time-series-data/monthly/?type=csv")
websave('monthly_spread_data.csv', "https://nowcasting-the-us-output-gap.herokuapp.com/time-series-data/monthly-spread/?type=csv")

q = load('quarterly_data.csv');
m1 = readtable('monthly_data.csv');
m2 = readtable('monthly_spread_data.csv');

%remove date columns
q(:,1)=[];
m1(:,1)=[];
m2(:,1)=[];

warning('off', 'MATLAB:illConditionedMatrix');

gapAndForecast = gap_calc(q,m1{:,1},m1{:,2},m1{:,3},m1{:,4},m1{:,5},m1{:,6},m1{:,7},m2{:,1},m2{:,2},m2{:,3},m2{:,4});

disp(gapAndForecast)