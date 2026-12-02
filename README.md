# Nowcasting the US output gap: backend

Backend for [outputgapnow.com](https://outputgapnow.com). It scrapes the input data, runs the output gap model (MATLAB code compiled to C) on a schedule, stores the results in Postgres and serves them to the website through a small Flask API. It runs on Heroku.

The website itself is in [crstnn/NowcastingTheUSOutputGap](https://github.com/crstnn/NowcastingTheUSOutputGap).

## Layout

| Path | What it is |
|---|---|
| `app.py` | Flask API the website reads from |
| `do_nowcast_c_interface.py` | The scheduled job: scrape data, run the model, save results |
| `populate_database.py`, `nowcast_base.py`, `db_utils.py`, `df_utils.py`, `utils.py`, `GLOBAL_VARS.py` | Data scraping, database and shared helpers |
| `MATLAB_code_v2/` | The authors' MATLAB model, as received |
| `matlab-codegen/` | Turns the model into C with MATLAB Coder (`update_model`) |
| `c_code/` | The generated C, its Makefile and the test that compares it with MATLAB |
| `bin/post_compile` | Run by Heroku on each deploy: compiles and checks the model |
| `scripts/` | Command-line helpers: code generation, deploying by hand, release, source hash check |
| `docs/` | How-to guides |
| `.github/workflows/` | CI, releases and deploys |

## Docs

- [Updating the backend code](docs/updating-backend-code.md), the place to start
- [matlab-codegen/README.md](matlab-codegen/README.md): code generation in detail
- [RELEASING.md](RELEASING.md): versions and deploys
- [Useful Heroku commands](docs/heroku-commands.md)
- [Editing the website](docs/frontend-editing.md)

## Conventions

- Python files: `snake_case.py`.
- New folders and docs: `kebab-case`, docs in `docs/`.
- MATLAB files keep the authors' names, since a file has to be named after its function. Don't rename or edit anything in `MATLAB_code_v2/` except through a model change.
- Commit messages and PR titles: [conventional commits](https://www.conventionalcommits.org), since they decide the version (see RELEASING.md).
