# Updating the model

The website runs the model in `matlab` as C code, produced by MATLAB
Coder. You never build that C code yourself: Heroku compiles it when the site is
deployed. No Linux machine or virtual machine is needed.

## After editing the model

1. Edit the `.m` files in `matlab` as usual. Check the model still runs
   in MATLAB.
2. Either in MATLAB:
   ```matlab
   cd codegen-tools
   update_model
   ```
   or from a terminal in the repository folder (finds MATLAB for you):
   ```
   python scripts/codegen.py
   ```
   It runs your model, regenerates the C code, checks the C gives the same
   answers as MATLAB, and ends with **THE SAME** or **CHANGED**.
3. Commit `matlab`, `server/c/generated` and `server/c/test`. Open a pull
   request. GitHub rebuilds the C on Linux and checks it again (CI).
4. Merge (squash). A pull request titled `feat:`, `fix:` or `build:` gets a new
   version and is deployed to Heroku automatically (see `RELEASING.md`). Heroku
   compiles the C and checks it once more; if that fails, the deploy stops and
   the site keeps running the previous version.

## What you need

- MATLAB with **MATLAB Coder** (any OS). Without Coder you can still run and
  edit the model, but someone with Coder must run `update_model`.
- Optional: a C compiler for MATLAB (`mex -setup C`; MinGW-w64 is a free
  add-on). Without one, step 3 of `update_model` is skipped and only GitHub
  checks the C.

## Commands

In MATLAB, run these from the `codegen-tools` folder. The terminal commands run
from the repository folder and start MATLAB for you.

| In MATLAB | In a terminal | Does |
|---|---|---|
| `update_model` | `python scripts/codegen.py` | Everything after editing the model (see below) |
| `build_codegen` | `python scripts/codegen.py --only-c` | Only regenerates `server/c/generated`, showing Coder's full output |
| `build_codegen('mex')` | | Only builds the MEX in `build/`, to try the compiled model in MATLAB |
| | `python scripts/codegen.py --test` | Checks `server/c/generated` is up to date, compiles it with gcc and compares it with the saved answers, as CI does. No MATLAB needed, but needs gcc and make |

`update_model` includes `build_codegen`. It runs:

1. the model in MATLAB, on the test data in `server/c/test/data`
2. `build_codegen('all')`: the C code, plus a MEX for the check. With no C
   compiler set up in MATLAB, `build_codegen('lib')` instead, skipping step 3
3. the MEX, compared with step 1; it stops if they differ
4. a comparison with `server/c/test/expected_gap.csv`: **THE SAME**, or **CHANGED**
   and the new answers are saved

It hides Coder's own messages. If generation fails, run `build_codegen` on its
own to see them.

The terminal commands find MATLAB on `PATH` or in the standard install folder
(newest release). Set `MATLAB` to the path of the `matlab` executable to choose
another.

## Rules

- `gap_calc.m` is the entry point: 12 data columns in, one column of output gap
  values out. If you change its inputs or outputs, `do_nowcast_c_interface.py`
  and `build_codegen.m` must change too.
- Never hand-edit `server/c/generated`; regenerate it. The generated files carry
  MathWorks' academic licence notice.

## Files

| Path | What it is |
|---|---|
| `codegen-tools/build_codegen.m` | The MATLAB Coder settings (replaces `gap_calc.prj`). |
| `codegen-tools/update_model.m` | The one command above. |
| `codegen-tools/load_test_inputs.m` | Reads the test data. |
| `server/c/generated/` | Generated C. Same `.m` files always give the same bytes. |
| `server/c/generated/SOURCE_HASH` | The `.m` files the C was made from, and their hash. CI (`scripts/source_hash.py`) fails if they change without `update_model` being run. Editing a file the model doesn't use, like `RUN_ME.m`, doesn't count. |
| `server/c/Makefile` | `make` builds `gap_calc.so` (Linux), `make dll` builds `gap_calc.dll` (Windows). |
| `server/c/test/` | Fixed test data, MATLAB's answers, and the checker. |
| `bin/post_compile` | Run by Heroku during each build: compile, then check. |

## How closely the C matches MATLAB

On the test data, every Linux build (Heroku-24, Ubuntu 24.04 and 22.04) gives
bit-identical results, identical to the old VM-built library, and within 7e-13
(relative) of MATLAB. The difference from MATLAB is rounding: MATLAB's matrix
library adds in a different order. Checks fail at 1e-9.
