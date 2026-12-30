# The nowcast on Google Cloud

The nowcast runs as a Cloud Run job. There is no web server and no Postgres: the
database is a SQLite file, and the website's data are static files.

```
Cloud Scheduler --> Cloud Run job "nowcast" (server/cloud_job.py)
                      1. copies nowcast.sqlite from the private bucket
                      2. scrapes the data and runs the model
                      3. saves nowcast.sqlite and publishes the files --> public bucket --> website
```

If a run fails before step 3, nothing is saved or published and the last nowcast stays up.

The files are the answers the API in `app.py` gives. To get a file's address from the
old API address, replace `/?type=` with a dot:

| API | File in `https://storage.googleapis.com/<project-id>-nowcast-public/` |
|---|---|
| `/gap-all-data/?type=json` | `gap-all-data.json` |
| `/time-series-data/gap/?type=csv` | `time-series-data/gap.csv` |
| `/historical-data/data-series/?type=csv&yearquarter=2026.75` | `historical-data/data-series/2026.75.csv` |
| `/version` | `version.json` |

**The website still reads from Heroku.** Heroku keeps running its last version until the
cutover below, and new server releases go to Google Cloud only.

## Setting up (once)

1. Create a Google Cloud project and link a billing account.
2. In Cloud Shell, clone this repository and run
   `PROJECT_ID=<project-id> GITHUB_REPO=crstnn/NowcastingTheUSOutputGap bash infra/gcp-setup.sh`.
   It asks for the FRED key and can be run again safely.
3. Add the five values it prints as GitHub Actions variables.
4. Copy the database on your own computer, from the repository folder. This only reads from Heroku:

   ```powershell
   pip install -r server/requirements.txt
   $env:DATABASE_URL = heroku config:get DATABASE_URL --app nowcasting-the-us-output-gap
   python scripts/copy_database.py nowcast.sqlite
   Remove-Item Env:DATABASE_URL
   ```

   Then upload `nowcast.sqlite` to the bucket `<project-id>-nowcast-state` in the Google Cloud console.
5. **Actions > Deploy server (Google Cloud) > Run workflow**, with the latest `server-v` version.
6. Run it once: Cloud Run > Jobs > nowcast > Execute. After that it follows the timetable.

## Cutover

1. Compare `time-series-data/gap.csv`, `monthly.csv`, `monthly-spread.csv` and `quarterly.csv` with
   Heroku's, after both have run. Look at `UMCSENT` in `monthly.csv` in particular: if
   TradingEconomics turns Google's servers away, the job carries on without the latest
   consumer sentiment and doesn't say so.
2. Point the website's links (`web/script.js` and `web/index.html`) at the files, and merge.
3. Once the site is right, take a last Postgres backup and close the Heroku app. The past
   nowcasts can't be recreated.

## Day to day

- **Run now:** Cloud Run > Jobs > nowcast > Execute. **Logs:** the same page. Nobody is told when a run fails.
- **Undo a bad run:** the private bucket keeps replaced copies of `nowcast.sqlite` for 7 days
  (Cloud Storage > the bucket > Show deleted data).
- **Timetable:** Cloud Scheduler. **Roll back:** run the deploy workflow with an older version.
- **Look at the data:** download `nowcast.sqlite` and open it in DataGrip or any SQLite tool.
- **Costs:** expected to stay in the free tier. The setup script adds a Cloud Run spend cap and an
  email alert; storage and downloads are covered by the alert only.
