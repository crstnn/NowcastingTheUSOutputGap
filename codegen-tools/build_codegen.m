function build_codegen(target)
%BUILD_CODEGEN Convert the model in MATLAB_code_v2 to C with MATLAB Coder.
%
%   build_codegen         generates the Linux C source into c_code/generated
%   build_codegen('mex')  builds a MEX file in build/ (for checking against MATLAB)
%   build_codegen('all')  does both
%
%   Runs on any OS with MATLAB Coder. The C is generated for a 64-bit Linux
%   target (Heroku), so it is the same whichever machine generates it. The
%   authors' .m files are only read, never changed.
%
%   Settings mirror MATLAB_code_v2/gap_calc.prj, which this script replaces.

    if nargin < 1, target = 'lib'; end

    here     = fileparts(mfilename('fullpath'));
    root     = fileparts(here);
    modelDir = fullfile(root, 'MATLAB_code_v2');
    buildDir = fullfile(root, 'build');
    outDir   = fullfile(root, 'c_code', 'generated');

    % 12 column vectors of any length, as passed in by do_nowcast_c_interface.py:
    % GDPC1, FEDFUNDS, UMCSENT, U2RATE, CPIAUCSL, INDPRO, HOUST, SP500, BAA, AAA, DGS10, DGS1
    col  = coder.typeof(0, [Inf 1], [1 0]);
    args = repmat({col}, 1, 12);

    if ~isfolder(buildDir), mkdir(buildDir); end
    oldPath = addpath(modelDir);
    cleanup = onCleanup(@() path(oldPath));

    if any(strcmp(target, {'mex', 'all'}))
        cfg = coder.config('mex');
        applyCommon(cfg);
        codegen('-config', cfg, 'gap_calc', '-args', args, ...
                '-d', fullfile(buildDir, 'mex'), '-o', fullfile(buildDir, 'gap_calc_mex'));
        fprintf('MEX written to %s\n', fullfile(buildDir, ['gap_calc_mex.' mexext]));
    end

    if any(strcmp(target, {'lib', 'all'}))
        cfg = coder.config('dll');
        applyCommon(cfg);
        cfg.TargetLang     = 'C';
        cfg.SupportNonFinite = true;   % the model relies on NaN for missing data
        cfg.GenCodeOnly    = true;
        cfg.GenerateReport = true;
        cfg.GenerateExampleMain = 'DoNotGenerate';
        cfg.HardwareImplementation.ProdHWDeviceType = 'Intel->x86-64 (Linux 64)';
        cfg.HardwareImplementation.TargetHWDeviceType = 'Intel->x86-64 (Linux 64)';
        cfg.InstructionSetExtensions = 'None';

        genDir = fullfile(buildDir, 'dll');
        if isfolder(genDir), rmdir(genDir, 's'); end
        codegen('-config', cfg, 'gap_calc', '-args', args, '-d', genDir);

        % Keep only the C source and headers; Coder's build files, .mat
        % files and report stay in build/ (not committed).
        if isfolder(outDir), rmdir(outDir, 's'); end
        mkdir(outDir);
        files = [dir(fullfile(genDir, '*.c')); dir(fullfile(genDir, '*.h'))];
        for k = 1:numel(files)
            copyfile(fullfile(genDir, files(k).name), outDir);
        end
        fprintf('%d C files written to %s\n', numel(files), outDir);
        writeSourceHash(root, modelDir, outDir);
    end
end

function writeSourceHash(root, modelDir, outDir)
% Record which .m files the C was generated from, and a hash of them, in
% c_code/generated/SOURCE_HASH. CI recomputes it (scripts/source_hash.py) to
% catch model edits committed without regenerating the C. Line endings are
% normalised so Windows and Linux checkouts give the same hash.
    deps = matlab.codetools.requiredFilesAndProducts(fullfile(modelDir, 'gap_calc.m'));
    deps = [deps, {[mfilename('fullpath') '.m']}];
    rel = sort(cellfun(@(f) strrep(f(numel(root) + 2:end), '\', '/'), deps, 'UniformOutput', false));

    md = java.security.MessageDigest.getInstance('SHA-256');
    for k = 1:numel(rel)
        fid = fopen(fullfile(root, rel{k}), 'r');
        bytes = fread(fid, Inf, '*uint8')';
        fclose(fid);
        crlf = find(bytes(1:end-1) == 13 & bytes(2:end) == 10);
        bytes(crlf) = [];
        md.update(typecast(unicode2native([rel{k} newline], 'UTF-8'), 'int8'));
        md.update(typecast(bytes, 'int8'));
    end
    hex = lower(reshape(dec2hex(typecast(md.digest(), 'uint8'), 2)', 1, []));

    fid = fopen(fullfile(outDir, 'SOURCE_HASH'), 'w');
    fprintf(fid, 'sha256 %s\n', hex);
    fprintf(fid, '%s\n', rel{:});
    fclose(fid);
    fprintf('Source hash of %d .m files written to c_code/generated/SOURCE_HASH\n', numel(rel));
end

function applyCommon(cfg)
% Settings from gap_calc.prj that affect the generated code.
    cfg.FilePartitionMethod = 'MapMFileToCFile';
    cfg.DynamicMemoryAllocation = 'Threshold';
    cfg.DynamicMemoryAllocationThreshold = 65536;
    cfg.StackUsageMax = 200000;
    cfg.SaturateOnIntegerOverflow = true;
    cfg.EnableOpenMP = true;    % as in the .prj; the model has no parfor, so the C has no OpenMP
end
