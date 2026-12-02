# Steps for updating the backend code

The site runs the MATLAB model as C code. You generate the C in MATLAB and commit it. Heroku compiles it when the site deploys, so you don't need a virtual machine and you don't push to Heroku yourself.

There's more detail in [matlab-codegen/README.md](../matlab-codegen/README.md) and [RELEASING.md](../RELEASING.md).

## What you need

1. MATLAB with the MATLAB Coder toolbox. Any OS works, including Windows.
2. Optional: a C compiler set up for MATLAB (`mex -setup C`, the MinGW-w64 add-on is free). With it, `update_model` also checks the generated code on your machine. Without it, GitHub still checks it.
3. Git and access to this repository on GitHub. Python 3 if you want to run things from a terminal instead of MATLAB.

## Updating the model

1. Make a branch and edit the `.m` files in `MATLAB_code_v2`. Check the model still runs in MATLAB (`RUN_ME.m`).
2. Regenerate the C code. Either in MATLAB:
   ```matlab
   cd matlab-codegen
   update_model
   ```
   or in a terminal from the repository folder:
   ```
   python scripts/codegen.py
   ```
   It runs the model, writes the C to `c_code/generated`, checks the C gives the same answers as MATLAB, and finishes with THE SAME or CHANGED.
3. Commit `MATLAB_code_v2`, `c_code/generated` and `c_code/test`, push, and open a pull request.
4. The PR title sets the next version:
   - `fix(matlab): ...` or `build: ...` is a patch (1.0.1 to 1.0.2)
   - `feat(matlab): ...` is a minor version (1.0.2 to 1.1.0)
   - `docs: ...` or `chore: ...` doesn't release anything
5. GitHub checks the PR: the C has been regenerated from the current `.m` files, it builds on Linux and matches MATLAB, and the title is in the right format. If it says the C is out of date, run `update_model` again and commit.
6. Squash and merge.

## Getting it onto the server

This happens by itself after the merge:

1. A version tag (e.g. `v1.0.2`) and a GitHub release listing the changes are created.
2. The checks run again on the tagged code.
3. The code goes to Heroku, which compiles the model and checks it once more. If anything fails, the site stays on the previous version.
4. The version that's live is at https://nowcasting-the-us-output-gap.herokuapp.com/version
5. The nowcast keeps running at its usual scheduled times.

To redeploy or roll back to a released version such as `1.0.1`:

- from your computer: `python scripts/deploy.py 1.0.1` (needs `heroku login`), or add `--github` to run it through GitHub instead
- or on GitHub: Actions, then "Deploy (Heroku)", then "Run workflow"

Heroku compiles and checks the model whichever way you deploy, so you don't need MATLAB or a compiler for this.

## Other commands

- `build_codegen` in MATLAB (from `matlab-codegen`), or `python scripts/codegen.py --only-c`: regenerate just the C, with Coder's full output. Useful when `update_model` says generation failed.
- `make_test_fixture` in MATLAB: rerun the model and save its answers as the new reference.
- `python scripts/codegen.py --test`: compile the C with gcc and compare it with the saved MATLAB answers. Doesn't need MATLAB, but needs gcc and make.

## bnfiltering

bnfiltering is deployed separately and hasn't changed. From the root of that repository run `git subtree push --prefix server heroku main`.
