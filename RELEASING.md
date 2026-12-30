# Releases and deploys

Merging a pull request into `main` releases and deploys what it changed. The two
halves of the repository have their own versions:

| The pull request touches | Tag | Deployed to |
|---|---|---|
| `server/` | `server-v<version>` | Google Cloud (not Heroku, see below) |
| `web/` | `web-v<version>` | GitHub Pages |
| both | both, with the same kind of bump | both, server first |
| only other folders | none | nothing |

Until the [cutover](docs/google-cloud.md#cutover), the website reads from Heroku, which stays on
the version it has. To update Heroku too, deploy to it by hand (below).

A model change counts as `server/`, because regenerating the C changes `server/c/`.

## What happens on each merge

`.github/workflows/release.yml` runs on every push to `main`:

1. **Release** (`scripts/release.sh`). For each half, from the commits that touched
   its folder since its last tag, it works out the next version (semver):

   | Commits since the last release | Bump | Example |
   |---|---|---|
   | any `type!:` or a `BREAKING CHANGE:` footer | major | 1.4.2 → 2.0.0 |
   | any `feat:` | minor | 1.4.2 → 1.5.0 |
   | any `fix:`, `perf:`, `refactor:`, `build:` | patch | 1.4.2 → 1.4.3 |
   | only `docs:`, `test:`, `ci:`, `chore:`, `style:` | none | |

   It tags the merged commit and publishes a GitHub release with the notes. Nothing
   is committed to `main`: versions live only in the tags.
2. **Check.** CI (`ci.yml`) runs on that commit: the Python compiles, and the model C
   is built in Heroku's own build image and compared with MATLAB, and the Google Cloud job
   runs on test data.
3. **Deploy**, only what was released:
   - `deploy-cloud-run.yml` builds the `server/` image, which compiles and checks the
     model again, and updates the Cloud Run job. Skipped until Google Cloud is set up.
   - `deploy-web.yml` publishes `web/` to GitHub Pages.

If a step fails, the later ones don't run and the running version stays up. The fix
is a new pull request, which makes the next version.

## Commit messages

Use [conventional commits](https://www.conventionalcommits.org): `type(scope): summary`.
Pull requests are checked by `commitlint.yml`. With a squash merge, the PR title
is the commit message, so it decides the bump.

## Useful commands

- Preview the next release locally (needs `git-cliff`, e.g. `pip install git-cliff`):
  `bash scripts/release.sh --dry-run`
- Redeploy or roll back the server on Google Cloud:
  **Actions > Deploy server (Google Cloud) > Run workflow**
- Deploy or roll back Heroku, e.g. to `1.0.9`, either way:
  - from your computer (needs `heroku login`): `python scripts/deploy.py 1.0.9`
  - on GitHub: **Actions > Deploy server (Heroku) > Run workflow**

  Both run `scripts/deploy.py`; `--dry-run` shows what would happen. Versions before
  1.0.8 can't be deployed, since they had the FRED key in the code.
- Redeploy or roll back the website: **Actions > Deploy web (GitHub Pages) > Run workflow**
- Which server version is live: `https://nowcasting-the-us-output-gap.herokuapp.com/version`

## One-time setup

- Repository secret `HEROKU_API_KEY`: a long-lived Heroku token, from
  `heroku authorizations:create -d "GitHub Actions deploy"`. Add it under
  Settings > Secrets and variables > Actions.
- Ruleset "main: pull requests only" on `main`: changes need a pull request
  with CI and commitlint passing; force pushes and deletion are blocked. Releases
  only push tags, so nothing needs to bypass it.
- Turn off Heroku's own "Automatic deploys" from GitHub, if it is on, so that
  only release commits are deployed.
- Secret scanning and push protection (Settings > Advanced Security) are on, since the
  repository is public. Keys still belong in Heroku config vars or `server/.env`, never in code.
- GitHub Pages: Settings > Pages > Source is "GitHub Actions", with the custom domain
  `outputgapnow.com`.
- The backend's history before December 2026 came from a private repository. It was
  rewritten to remove credentials, so "backend PR 9" in a commit message refers to a
  pull request there.
