function update_model()
%UPDATE_MODEL Run after editing the model in MATLAB_code_v2. One command:
%
%   >> cd matlab-codegen
%   >> update_model
%
%   1. runs the edited model in MATLAB on the saved test data
%   2. regenerates the C code in c_code/generated (needs MATLAB Coder)
%   3. checks the generated code gives MATLAB's answers (needs a C compiler
%      set up with "mex -setup C"; skipped with a warning if there is none)
%   4. says whether results are THE SAME or CHANGED and what to commit
%
%   Heroku compiles the C itself when you deploy; you never build it here.

    here = fileparts(mfilename('fullpath'));
    root = fileparts(here);
    expectedFile = fullfile(root, 'c_code', 'test', 'expected_gap.csv');
    addpath(fullfile(root, 'MATLAB_code_v2'));
    buildDir = fullfile(root, 'build');
    if ~isfolder(buildDir), mkdir(buildDir); end  % on a fresh clone; addpath skips missing folders
    addpath(buildDir);

    if ~license('test', 'MATLAB_Coder') || exist('codegen', 'file') == 0
        error(['MATLAB Coder is not available. You can still run the model in MATLAB, ' ...
               'but regenerating the C code needs a MATLAB Coder licence.']);
    end
    haveCompiler = ~isempty(mex.getCompilerConfigurations('C', 'Selected'));

    fprintf('1/3 Running the model in MATLAB...\n');
    in  = load_test_inputs();
    gap = gap_calc(in{:});
    saved = readmatrix(expectedFile);
    changed = resultsChanged(saved, gap);

    fprintf('2/3 Generating C code (a few minutes)...\n');
    clear gap_calc_mex
    target = 'lib';
    if haveCompiler, target = 'all'; end
    try
        evalc('build_codegen(target)');
    catch err
        fprintf(2, '%s\n', err.message);
        error('C code generation failed. Run build_codegen(''lib'') to see the full Coder output.');
    end

    if haveCompiler
        fprintf('3/3 Checking the generated code against MATLAB...\n');
        gapMex = gap_calc_mex(in{:});
        if resultsChanged(gap, gapMex)
            error('The generated code does NOT match MATLAB. Do not commit; ask for help.');
        end
        fprintf('    generated code matches MATLAB\n');
    else
        warning(['No C compiler set up, so the generated code was not checked here. ' ...
                 'GitHub will still check it when you open a pull request.']);
    end

    if changed
        fid = fopen(expectedFile, 'w');
        fprintf(fid, '%.17g\n', gap);
        fclose(fid);
        fprintf('\nResults CHANGED. Saved the new answers to c_code/test/expected_gap.csv.\n');
    else
        fprintf('\nResults are THE SAME as before.\n');
    end
    fprintf(['Commit these folders: MATLAB_code_v2, c_code/generated, c_code/test\n' ...
             '(git shows only the files that actually changed).\n']);
end

function tf = resultsChanged(ref, x)
%RESULTSCHANGED true if x is not the same answer as ref.
%   Both are column vectors of output gap values; NaN may appear in either.
%   Expect differences around 1e-13 from rounding alone (MATLAB's maths
%   library vs Coder's C loops), even when nothing in the model changed.

    tol = 1e-9;   % same relative tolerance as c_code/test/check_gap_calc.py
    ref = ref(:); x = x(:);
    if numel(ref) ~= numel(x) || any(isnan(ref) ~= isnan(x))
        tf = true;
        return
    end
    ok = ~isnan(ref);
    rel = abs(x(ok) - ref(ok)) ./ max(abs(ref(ok)), 1e-12);
    tf = any(rel > tol);
end
