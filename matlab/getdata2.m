function [y_mf, nHF, nLF, rawdata] = getdata2(GDPC1,FEDFUNDS,UMCSENT,U2RATE,CPIAUCSL,INDPRO,HOUST,SP500,BAA,AAA,DGS10,DGS1)
    %% Get Data

    m1 = [FEDFUNDS UMCSENT U2RATE CPIAUCSL INDPRO HOUST SP500];
    m2 = [BAA AAA DGS10 DGS1];
    
    if size(m1,1) - size(m2,1) ~=0
        nm1 = size(m1,1);
        nm2 = size(m2,1);

       if size(m1,1) > size(m2,1)

          BAA = [BAA; NaN];
          AAA = [AAA; NaN];
          DGS10 = [DGS10; NaN];
          DGS1 = [DGS1; NaN];

       else
          FEDFUNDS = [FEDFUNDS; NaN];
          UMCSENT = [UMCSENT; NaN];
          U2RATE = [U2RATE; NaN];
          CPIAUCSL = [CPIAUCSL; NaN];
          INDPRO = [INDPRO; NaN];
          HOUST = [HOUST; NaN];
          SP500 = [SP500; NaN];
        
       end
    end
    
    
    %construct term spread and BAA-AAA
    spreads = [DGS10 - DGS1 BAA - AAA];

    rawdata = [FEDFUNDS UMCSENT U2RATE CPIAUCSL ...
        INDPRO HOUST spreads SP500]; 

    %to splice the older S&P500 data as FRED only has the last 10 years
    % rawdata.yahoo_SP500 = xlsread('data_mf_new.xlsx','monthly_data_Fred','K7:K646');
    % 
    % rawdata.m(1:size(rawdata.yahoo_SP500,1),7) = rawdata.yahoo_SP500;

    % data transformation codes
    % trans_code.q = xlsread('data_mf_new.xlsx','quarterly_data_Fred','j7:j7');
    % trans_code.m = xlsread('data_mf_new.xlsx','monthly_data_Fred','m16:m24');if size(rawdata.m1,1) - size(rawdata.m2,1) ~=0

    trans_code.q = 1;
    trans_code.m = [2;0;0;1;0;0;1;1;1];

    %% Prompt input for Michigan Survey Data for latest month which does not update into FRED

    % disp('****INPUT REQUIRED(1 of 2)****');
    % disp('Even if you have downloaded most recent FRED data following instructions in _readme.txt,')
    % disp('latest consumer sentiment observation is only available with one month lag in FRED.')
    % disp('Instead, most recent observation is available at <a href="http://www.sca.isr.umich.edu">http://www.sca.isr.umich.edu</a>.')
    % disp('(If you click link, Michigan survey website will open after running program.')
    % disp('Otherwise, paste link into browser to get latest observation.)')
    % disp('Choose below whether to input most recent monthly observation of consumer sentiment.') 
    % disp('Either enter positive value of monthly observation numerically (e.g. 75.2 for July 2020)');
    % disp('or enter 0 and conditional projection will be used instead: ');
    % 
    % prompt = '';
    % michigan_survey_input = input(prompt);
    % 
    % if michigan_survey_input > 0
    %    rawdata.m(end,2) =  michigan_survey_input;    
    % end


    %Rearrange to put financial variables after FFR and before other macro
    %vaiables
    rawdata = [rawdata(:,1) rawdata(:,end-2:end) rawdata(:,2:end-3)];

    %trans_code.m  is already in the correct order

    %% adjustment for consumer sentiment. Fill in the NaNs as the data was not monthly early in the sample
     rawdata(1,5) = 88.3; % value of index Nov 1966
     for i=2:134           % 639 is March 2020
         if isnan(rawdata(i,5))
            rawdata(i,5) = rawdata(i-1,5);
         end
     end
     
    %% Dynamic demeaning for consumer sentiment
    % The Michigan consumer sentiment index appears to have experienced a
    % persistent post-Covid level shift. To avoid treating this lower level
    % as a directly comparable cyclical signal, demean sentiment using a
    % 40-month rolling mean.
    y = rawdata(:,5);
    [T,N] = size(y);
    y_adjust = NaN(T,N);

    for ii= 1:N
        y_adjust(1:40,ii) = y(1:40,ii) - mean(y(1:40,ii));
        for jj = 41:T
            y_adjust(jj,ii) = y(jj,ii) - mean(y(jj-39:jj,ii));
        end
    end

    rawdata(:,5) = y_adjust;

    %rawdata.m     = rawdata.m(:,m_indi);
    %trans_code.m  = trans_code.m(m_indi',1);

    [tLF,nLF] = size(GDPC1);
    [tHF,nHF] = size(rawdata);

    %codegen
    y_m = zeros(tHF,nHF);
    y_q = zeros(tLF,nLF);

     % transform monthly data
     for jj = 1:nHF
         if trans_code.m(jj) == 0
             y_m(:,jj) = rawdata(:,jj);
         elseif trans_code.m(jj) == 1 %log difference or percentage change
             y_m(:,jj) = [NaN;100*diff(log(rawdata(:,jj)))];
         elseif trans_code.m(jj) == 2 %differenced
              y_m(:,jj) = [NaN;diff(rawdata(:,jj))];
         elseif trans_code.m(jj) == 3 %log level
             y_m(:,jj) = log(rawdata(:,jj));
         end    
     end

      % transform quarterly data data (see the code as above)
     for jj = 1:nLF
         if trans_code.q(jj) == 0
             y_q(:,jj) = GDPC1(:,jj);
         elseif trans_code.q(jj) == 1
             y_q(:,jj) = [NaN;100*diff(log(GDPC1(:,jj)))];
         end
     end


    % Cut first quarter of observations due to differencing
    y_q(1,:) = []; y_m(1:3,:) = [];

    %fill up the rest of the quarter of monthly observations with NaNs if
    %complete quarter is not yet there

    if mod(size(y_m,1),3) > 0

        if mod(size(y_m,1),3) == 2 %put 1 NaN if we have 2 months of the quarter
            y_m = [y_m;NaN(1,size(y_m,2))];
        elseif mod(size(y_m,1),3) == 1 %put 2 NaN if we have 1 months of the quarter
            y_m = [y_m;NaN(2,size(y_m,2))];
        end
    end
    
    

    %fill up quarterly data with NaN if we have some monthly data
    q_to_fill = size(y_m,1)/3 - size(y_q,1);
    y_q = [y_q;NaN(q_to_fill,size(y_q,2))];

    %stack the monthly observations into a form for the quarterly VAR
    y_m_stack = [y_m(1:3:end,:) y_m(2:3:end,:) y_m(3:3:end,:)];

    y_mf = [y_m_stack y_q];
end