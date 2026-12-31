# Nowcasting the US output gap

Live nowcasts of the US output gap at [outputgapnow.com](https://outputgapnow.com), using the mixed-frequency Bayesian VAR model of Berger, Morley and Wong. A project with Prof. Tino Berger, Prof. James Morley and Dr. Benjamin Wong.

The website is a static page on GitHub Pages. It reads from a small Flask API on Heroku, which also scrapes the input data and runs the model (MATLAB code compiled to C) on a schedule. This is moving to a scheduled job on Google Cloud: see [docs/google-cloud.md](docs/google-cloud.md).

## Layout

| Path | What it is |
|---|---|
| `web/` | The website, published to GitHub Pages as it is |
| `server/` | What Heroku runs: the API (`app.py`), the scheduled job (`do_nowcast_c_interface.py`), data scraping and database helpers |
| `server/cloud_job.py`, `server/Dockerfile` | The Google Cloud version of the scheduled job, which publishes the API's answers as files |
| `server/github_known_hosts` | GitHub's own SSH keys, from https://api.github.com/meta, so the job knows it is talking to GitHub |
| `server/c/` | The model as generated C, its Makefile and the test that compares it with MATLAB |
| `server/bin/post_compile` | Run by Heroku on each deploy: compiles and checks the model |
| `matlab/` | The authors' MATLAB model |
| `codegen-tools/` | Turns the model into C with MATLAB Coder (`update_model`) |
| `scripts/` | Command-line helpers: code generation, deploying by hand, release, source hash check |
| `infra/` | One-time Google Cloud setup, and the starting files of the data repository |
| `docs/` | How-to guides |
| `.github/workflows/` | CI, releases and deploys |

## Docs

- [Updating the model or backend](docs/updating-backend-code.md)
- [Editing the website](docs/frontend-editing.md)
- [codegen-tools/README.md](codegen-tools/README.md): code generation in detail
- [RELEASING.md](RELEASING.md): versions and deploys
- [The nowcast on Google Cloud](docs/google-cloud.md): setup, cutover from Heroku, day to day
- [Useful Heroku commands](docs/heroku-commands.md)

## Running locally

Settings come from environment variables: config vars on Heroku, a `.env` file on your computer.
In `server/`, copy `.env.example` to `.env` and fill it in. `.env` is git-ignored, so keys never reach the repo.
To copy the FRED key from Heroku without pasting it anywhere:

```powershell
"FRED_API_KEY=$(heroku config:get FRED_API_KEY --app nowcasting-the-us-output-gap)" | Add-Content server/.env
```

## Conventions

- Python files: `snake_case.py`.
- Anything Heroku runs goes in `server/`; anything the website serves goes in `web/`.
- New folders and docs: `kebab-case`, docs in `docs/`.
- MATLAB files keep the authors' names, since a file has to be named after its function. Don't rename or edit anything in `matlab/` except through a model change.
- Commit messages and PR titles: [conventional commits](https://www.conventionalcommits.org), since they decide the version (see RELEASING.md).

## Licence

The website in `web/` is under [CC0](web/LICENSE). The model in `matlab/` belongs to its authors. The C in `server/c/generated/` was made with an academic MATLAB licence, as the notice in each file says.
