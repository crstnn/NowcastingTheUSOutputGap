# Releases and deploys

Merging a pull request into `main` releases and deploys it. Nobody runs
`git push heroku main` any more.

## What happens on each merge

`.github/workflows/release.yml` runs on every push to `main`:

1. **Release** (`scripts/release.sh`). From the commit messages since the last
   tag it works out the next version (semver):

   | Commits since the last release | Bump | Example |
   |---|---|---|
   | any `type!:` or a `BREAKING CHANGE:` footer | major | 1.4.2 → 2.0.0 |
   | any `feat:` | minor | 1.4.2 → 1.5.0 |
   | any `fix:`, `perf:`, `refactor:`, `build:` | patch | 1.4.2 → 1.4.3 |
   | only `docs:`, `test:`, `ci:`, `chore:`, `style:` | none: nothing is released or deployed | |

   If something is releasable, it pushes one commit `chore(release): <version>`
   (updating `VERSION` and `CHANGELOG.md`), the tag `v<version>`, and a GitHub
   release with the notes.
2. **Check.** The model C at that tag is built and compared with MATLAB
   (`model-check.yml`).
3. **Deploy** (`deploy.yml`). The tag is pushed to Heroku. Heroku builds it,
   compiling and checking the model again in `bin/post_compile`. The workflow
   then waits for `/version` to report the new version.

If any step fails, nothing further happens and Heroku keeps the running version.
The fix is a new pull request, which makes the next version.

## Commit messages

Use [conventional commits](https://www.conventionalcommits.org): `type(scope): summary`.
Pull requests are checked by `commitlint.yml`. With a squash merge, the PR title
is the commit message, so it decides the bump.

## Useful commands

- Preview the next release locally (needs `git-cliff`, e.g. `pip install git-cliff`):
  `bash scripts/release.sh --dry-run`
- Redeploy or roll back: **Actions > Deploy (Heroku) > Run workflow** with a
  released version, e.g. `1.0.0`.
- Which version is live: `https://nowcasting-the-us-output-gap.herokuapp.com/version`

## One-time setup

- Repository secret `HEROKU_API_KEY`: a long-lived Heroku token, from
  `heroku authorizations:create -d "GitHub Actions deploy"`. Add it under
  Settings > Secrets and variables > Actions.
- Turn off Heroku's own "Automatic deploys" from GitHub, if it is on, so that
  only release commits are deployed.
