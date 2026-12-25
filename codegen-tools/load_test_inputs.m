function in = load_test_inputs(dataDir)
%LOAD_TEST_INPUTS The 12 gap_calc inputs from the fixture CSVs in server/c/test/data.
%   Returns a 1x12 cell in gap_calc's argument order. Empty cells become NaN,
%   as in the Python backend.

    if nargin < 1
        dataDir = fullfile(fileparts(fileparts(mfilename('fullpath'))), 'server', 'c', 'test', 'data');
    end
    q  = readCols(fullfile(dataDir, 'quarterly_data.csv'));       % date, GDPC1
    m1 = readCols(fullfile(dataDir, 'monthly_data.csv'));         % date, FEDFUNDS .. SP500
    m2 = readCols(fullfile(dataDir, 'monthly_spread_data.csv'));  % date, BAA AAA DGS10 DGS1

    in = [{q(:,2)}, num2cell(m1(:,2:8), 1), num2cell(m2(:,2:5), 1)];
end

function x = readCols(file)
    x = readmatrix(file, 'FileType', 'text', 'Delimiter', ',', 'NumHeaderLines', 0, ...
                   'OutputType', 'double');
end
