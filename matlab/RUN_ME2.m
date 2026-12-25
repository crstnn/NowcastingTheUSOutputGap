
%Run scrapping program
	if ismac
		% Code to run on Mac or Unix platform
		system('scraper\MAC_OS\scrape.app');
	elseif ispc
		% Code to run on Windows platform
		system('scraper\scrape.exe');
	else
		disp('Platform necessary for the data scraping tool is not supported')
	end

q = load('quarterly_data.csv');
m1 = readtable('monthly_data.csv');
m2 = readtable('monthly_spread_data.csv');

gapAndForecast = test_func_two(q,m1.Var1,m1.Var2,m1.Var3,m1.Var4,m1.Var5,m1.Var6,m1.Var7,m2.Var1,m2.Var2,m2.Var3,m2.Var4);

disp(gapAndForecast)

