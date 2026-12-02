# Useful Heroku commands

Run these after `heroku login`, from the repository folder or with `--app nowcasting-the-us-output-gap`.

Look at the database:

```
heroku pg:psql
\d
SELECT * FROM "TABLENAME";
```

Run the nowcast now instead of waiting for the scheduler (this writes to the database):

```
heroku run python do_nowcast_c_interface.py
```

Back up the database first if you're unsure:

```
heroku pg:backups:capture
heroku pg:backups
```

Merging a pull request releases and deploys automatically, see [RELEASING.md](../RELEASING.md).
To deploy or roll back by hand, use `python scripts/deploy.py <version>` rather than
`git push heroku main`: it deploys a released version with its version number, so
`/version` stays correct.
