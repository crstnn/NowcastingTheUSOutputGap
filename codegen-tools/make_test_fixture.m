function make_test_fixture()
%MAKE_TEST_FIXTURE Run gap_calc in MATLAB on the fixture CSVs and save the answer.
%   Writes c_code/test/expected_gap.csv (17 significant digits, so every bit
%   of each double survives). If build/gap_calc_mex exists, also runs it and
%   reports the largest difference from MATLAB.

    here = fileparts(mfilename('fullpath'));
    root = fileparts(here);
    addpath(fullfile(root, 'MATLAB_code_v2'));
    if isfolder(fullfile(root, 'build')), addpath(fullfile(root, 'build')); end  % MEX, if built

    in = load_test_inputs();
    fprintf('Inputs: %d quarterly rows, %d monthly rows, %d spread rows\n', ...
            numel(in{1}), numel(in{2}), numel(in{9}));

    gap = gap_calc(in{:});
    out = fullfile(root, 'c_code', 'test', 'expected_gap.csv');
    fid = fopen(out, 'w');
    fprintf(fid, '%.17g\n', gap);
    fclose(fid);
    fprintf('MATLAB: %d values written to %s\n', numel(gap), out);

    if exist('gap_calc_mex', 'file') == 3
        gapMex = gap_calc_mex(in{:});
        report('MEX', gap, gapMex);
    end
end

function report(name, ref, x)
    if ~isequal(size(ref), size(x))
        fprintf('%s: DIFFERENT LENGTH (%d vs %d)\n', name, numel(x), numel(ref));
        return
    end
    nanMismatch = nnz(isnan(ref) ~= isnan(x));
    ok = ~isnan(ref);
    d = abs(x(ok) - ref(ok));
    rel = d ./ max(abs(ref(ok)), 1e-12);
    fprintf('%s vs MATLAB: %d values, %d identical bits, max abs diff %.3g, max rel diff %.3g, NaN mismatches %d\n', ...
            name, numel(ref), nnz(x(ok) == ref(ok)), max([d; 0]), max([rel; 0]), nanMismatch);
end
