# The nowcast on Google Cloud

The nowcast runs as a Cloud Run job. There is no web server and no Postgres: the
database is a SQLite file, and the website's data are static files on GitHub Pages.

```
Cloud Scheduler --> Cloud Run job "nowcast" (server/cloud_job.py)
                      1. copies nowcast.sqlite from the private bucket
                      2. scrapes the data and runs the model
                      3. saves nowcast.sqlite and pushes the files --> output-gap-data repository
                                                                       --> GitHub Pages --> website
```

If a run fails before step 3, nothing is saved or published and the last nowcast stays up.

Nothing on Google Cloud is public. A public bucket would be simpler, but Google charges for
every download and can't cap that, so an attack could run up a large bill. GitHub Pages
doesn't charge for traffic. New files take a minute or two to publish, and browsers can keep
the old ones for 10 minutes.

The files are the answers the API in `app.py` gives, in every format it has:

| API | File in `https://crstnn.github.io/output-gap-data/` |
|---|---|
| `/gap-all-data/?type=json` | `gap-all-data.json` |
| `/time-series-data/gap/?type=json` (or `xml`) | `time-series-data/gap.json` (or `.xml`) |
| `/time-series-data/gap/?type=text` | `time-series-data/gap.html` |
| `/time-series-data/gap/?type=csv` | `time-series-data/gap_data.csv`, the name it downloads as |
| `/historical-data/data-series/?type=json&yearquarter=2026.75` | `historical-data/data-series/2026.75.json` |
| `/historical-data/data-series/?type=csv&yearquarter=2026.75` | `historical-data/data-series/historical_nowcasts_2026Q4.csv` |
| `/version` | `version.json` |

**The website still reads from Heroku.** Heroku keeps running its last version until the
cutover below, and new server releases go to Google Cloud only.

## Setting up (once)

1. Create a Google Cloud project and link a billing account.
2. In Cloud Shell, clone this repository and run
   `PROJECT_ID=<project-id> GITHUB_REPO=crstnn/NowcastingTheUSOutputGap bash infra/gcp-setup.sh`.
   It asks for the FRED key and for the email addresses to tell when the nowcast stops working
   (they aren't stored in this repository). It can be run again safely.
3. Add the five values it prints as GitHub Actions variables in this repository.
4. Create a public repository `output-gap-data` holding what is in `infra/output-gap-data/`
   (including `.github`). In its settings:
   - **Pages > Source**: GitHub Actions.
   - **Deploy keys > Add deploy key**: the key the script printed, with **Allow write access** ticked.
     It can only push to that repository and isn't tied to anyone's account.
5. Copy the database on your own computer, from the repository folder. This only reads from Heroku:

   ```powershell
   pip install -r server/requirements.txt
   $env:DATABASE_URL = heroku config:get DATABASE_URL --app nowcasting-the-us-output-gap
   python scripts/copy_database.py nowcast.sqlite
   Remove-Item Env:DATABASE_URL
   ```

   Then upload `nowcast.sqlite` to the bucket `<project-id>-nowcast-state` in the Google Cloud console.
6. **Actions > Deploy server (Google Cloud) > Run workflow**, with the latest `server-v` version.
7. Run it once: Cloud Run > Jobs > nowcast > Execute. After that it follows the timetable.

## Cutover

1. Compare the CSV files in `time-series-data/` with Heroku's, after both have run. Look at
   `UMCSENT` in `monthly_data.csv` in particular: if
   TradingEconomics turns Google's servers away, the job still publishes, but without the latest
   consumer sentiment, and shows as failed.
2. Point the website's links (`web/script.js` and `web/index.html`) at the files, and merge.
3. Once the site is right, take a last Postgres backup and close the Heroku app. The past
   nowcasts can't be recreated.

## Day to day

- **Run now:** Cloud Run > Jobs > nowcast > Execute. **Logs:** the same page.
- **Emails:** Google emails the people entered during setup when no run has fully succeeded for 20 hours.
  A single failed run is normal, as the next one catches up. Change who gets them in Monitoring > Alerting.
- **Undo a bad run:** the private bucket keeps replaced copies of `nowcast.sqlite` for 7 days
  (Cloud Storage > the bucket > Show deleted data).
- **Timetable:** Cloud Scheduler. **Roll back:** run the deploy workflow with an older version.
- **Look at the data:** download `nowcast.sqlite` and open it in DataGrip or any SQLite tool.
- **Stop the job publishing:** delete its deploy key in the `output-gap-data` settings. For a new one,
  delete the `data-deploy-key` secret, run the setup script again and add the key it prints.
- **Costs:** expected to stay in the free tier. The setup script adds a Cloud Run spend cap and an
  email alert.
