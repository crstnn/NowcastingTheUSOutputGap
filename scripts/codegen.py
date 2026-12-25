"""Run the MATLAB Coder workflow from a terminal, without opening MATLAB.

    python scripts/codegen.py            run update_model: model in MATLAB, regenerate
                                         server/c/generated, check it, report THE SAME / CHANGED
    python scripts/codegen.py --only-c   regenerate server/c/generated only (build_codegen)
    python scripts/codegen.py --test     no MATLAB needed: check server/c/generated is up to date,
                                         compile it with gcc and compare with MATLAB's saved answers

MATLAB is found from the MATLAB environment variable (path to the matlab
executable), then PATH, then the standard install folders (newest release).
Only the standard library is used.
"""
import argparse
import glob
import os
import platform
import shutil
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))


def find_matlab():
    if os.environ.get('MATLAB'):
        path = os.environ['MATLAB']
        return path if os.path.isfile(path) else None
    on_path = shutil.which('matlab')
    if on_path:
        return on_path
    patterns = {
        'Windows': [r'C:\Program Files\MATLAB\R*\bin\matlab.exe'],
        'Darwin': ['/Applications/MATLAB_R*.app/bin/matlab'],
    }.get(platform.system(), ['/usr/local/MATLAB/R*/bin/matlab', '/opt/MATLAB/R*/bin/matlab'])
    found = sorted(p for pattern in patterns for p in glob.glob(pattern))
    return found[-1] if found else None  # R2026a sorts after R2021a


def run(cmd, **kwargs):
    print('$ ' + ' '.join(cmd), flush=True)
    return subprocess.call(cmd, cwd=ROOT, **kwargs)


def run_matlab(statement):
    matlab = find_matlab()
    if not matlab:
        print('MATLAB not found. Add it to PATH or set MATLAB to the path of the matlab '
              'executable, e.g. MATLAB="C:\\Program Files\\MATLAB\\R2026a\\bin\\matlab.exe".\n'
              'Without MATLAB you can still run: python scripts/codegen.py --test', file=sys.stderr)
        return 1
    print(f'Using {matlab}')
    return run([matlab, '-batch', f"cd('codegen-tools'); {statement}"])


def test_c():
    make = next((m for m in ('make', 'mingw32-make', 'gmake') if shutil.which(m)), None)
    if not make or not shutil.which('gcc'):
        print('Needs gcc and make on PATH (on Windows: MinGW-w64).', file=sys.stderr)
        return 1
    windows = platform.system() == 'Windows'
    target, lib = ('dll', 'gap_calc.dll') if windows else ('gap_calc.so', 'gap_calc.so')
    lib_path = os.path.join('server', 'c', lib)
    if os.path.exists(os.path.join(ROOT, lib_path)):
        os.remove(os.path.join(ROOT, lib_path))  # always rebuild from server/c/generated
    return (run([sys.executable, os.path.join('scripts', 'source_hash.py')])
            or run([make, '-C', 'server/c', target])
            or run([sys.executable, os.path.join('server', 'c', 'test', 'check_gap_calc.py'), lib_path]))


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    mode = ap.add_mutually_exclusive_group()
    mode.add_argument('--only-c', action='store_true', help='regenerate server/c/generated only')
    mode.add_argument('--test', action='store_true', help='compile the C and compare with MATLAB (no MATLAB needed)')
    args = ap.parse_args()
    if args.test:
        return test_c()
    if args.only_c:
        return run_matlab("build_codegen('lib')")
    return run_matlab('update_model')


if __name__ == '__main__':
    sys.exit(main())
