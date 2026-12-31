#!/usr/bin/env bash
# One-time Google Cloud setup for the nowcast job (see docs/google-cloud.md).
# Same approach as BeveridgeNelsonFilter. Run in Cloud Shell as a project owner:
#
#   PROJECT_ID=my-nowcast-project GITHUB_REPO=crstnn/NowcastingTheUSOutputGap bash infra/gcp-setup.sh
#
# Running it again is safe. Budget amounts are in the billing account's currency.
set -euo pipefail

PROJECT_ID="${PROJECT_ID:?set PROJECT_ID}"
GITHUB_REPO="${GITHUB_REPO:?set GITHUB_REPO (owner/name)}"
REGION="${REGION:-us-central1}"   # a Tier 1 Cloud Run region (lowest prices, free tier)
SPEND_CAP="${SPEND_CAP:-6}"         # Cloud Run, hard stop; below the real limit because enforcement lags
ALERT_BUDGET="${ALERT_BUDGET:-7}"   # whole project, email alerts only

gcloud config set project "$PROJECT_ID"
PROJECT_NUMBER="$(gcloud projects describe "$PROJECT_ID" --format='value(projectNumber)')"

gcloud services enable run.googleapis.com artifactregistry.googleapis.com \
  iamcredentials.googleapis.com secretmanager.googleapis.com sts.googleapis.com storage.googleapis.com \
  cloudscheduler.googleapis.com monitoring.googleapis.com billingbudgets.googleapis.com

# Container images
gcloud artifacts repositories describe nowcast --location="$REGION" >/dev/null 2>&1 || \
  gcloud artifacts repositories create nowcast --repository-format=docker --location="$REGION" \
    --description="Nowcast job images"
cat > /tmp/nowcast-cleanup.json <<'EOF'
[
  {"name": "keep-newest-2", "action": {"type": "Keep"}, "mostRecentVersions": {"keepCount": 2}},
  {"name": "delete-rest", "action": {"type": "Delete"}, "condition": {"tagState": "ANY"}}
]
EOF
gcloud artifacts repositories set-cleanup-policies nowcast --location="$REGION" \
  --policy=/tmp/nowcast-cleanup.json --no-dry-run

# Service accounts
DEPLOY_SA="nowcast-deployer@${PROJECT_ID}.iam.gserviceaccount.com"
RUNTIME_SA="nowcast-runtime@${PROJECT_ID}.iam.gserviceaccount.com"
gcloud iam service-accounts describe "$DEPLOY_SA" >/dev/null 2>&1 || \
  gcloud iam service-accounts create nowcast-deployer --display-name="Nowcast deploy (GitHub Actions)"
gcloud iam service-accounts describe "$RUNTIME_SA" >/dev/null 2>&1 || \
  gcloud iam service-accounts create nowcast-runtime --display-name="Nowcast Cloud Run runtime"

for role in roles/run.admin roles/artifactregistry.writer; do
  gcloud projects add-iam-policy-binding "$PROJECT_ID" --member="serviceAccount:${DEPLOY_SA}" \
    --role="$role" --condition=None >/dev/null
done
gcloud iam service-accounts add-iam-policy-binding "$RUNTIME_SA" \
  --member="serviceAccount:${DEPLOY_SA}" --role=roles/iam.serviceAccountUser >/dev/null

# FRED API key (prompted; never stored in the repository)
if ! gcloud secrets describe fred-api-key >/dev/null 2>&1; then
  read -r -s -p "FRED API key: " FRED_KEY; echo
  printf '%s' "$FRED_KEY" | gcloud secrets create fred-api-key --data-file=- --replication-policy=automatic
fi

# The key that lets the job push to the data repository, and to nothing else. Its private
# half is only ever stored here; the public half is printed at the end.
KEY_DIR="$(mktemp -d)"
if ! gcloud secrets describe data-deploy-key >/dev/null 2>&1; then
  ssh-keygen -q -t ed25519 -N '' -C 'nowcast job' -f "$KEY_DIR/new"
  gcloud secrets create data-deploy-key --data-file="$KEY_DIR/new" --replication-policy=automatic
fi
(umask 077; gcloud secrets versions access latest --secret=data-deploy-key > "$KEY_DIR/key")
DATA_PUBLIC_KEY="$(ssh-keygen -y -f "$KEY_DIR/key")"
rm -rf "$KEY_DIR"

for secret in fred-api-key data-deploy-key; do
  gcloud secrets add-iam-policy-binding "$secret" --member="serviceAccount:${RUNTIME_SA}" \
    --role=roles/secretmanager.secretAccessor >/dev/null
done

# The database. Nothing in this project is public: the website's files are on GitHub Pages
STATE_BUCKET="gs://${PROJECT_ID}-nowcast-state"
gcloud storage buckets describe "$STATE_BUCKET" >/dev/null 2>&1 || \
  gcloud storage buckets create "$STATE_BUCKET" --location="$REGION" \
    --uniform-bucket-level-access --public-access-prevention
gcloud storage buckets add-iam-policy-binding "$STATE_BUCKET" \
  --member="serviceAccount:${RUNTIME_SA}" --role=roles/storage.objectUser >/dev/null

# The timetable (UTC): 13:00, 14:00, 14:30, 15:30, 19:30, 20:30 and 23:30.
# Two entries, as three are free per billing account.
SCHEDULER_SA="nowcast-scheduler@${PROJECT_ID}.iam.gserviceaccount.com"
gcloud iam service-accounts describe "$SCHEDULER_SA" >/dev/null 2>&1 || \
  gcloud iam service-accounts create nowcast-scheduler --display-name="Starts the nowcast job"
gcloud projects add-iam-policy-binding "$PROJECT_ID" --member="serviceAccount:${SCHEDULER_SA}" \
  --role=roles/run.invoker --condition=None >/dev/null
schedule() {  # name, cron times
  gcloud scheduler jobs describe "$1" --location="$REGION" >/dev/null 2>&1 || \
    gcloud scheduler jobs create http "$1" --location="$REGION" --schedule="$2" --time-zone=Etc/UTC \
      --http-method=POST --oauth-service-account-email="$SCHEDULER_SA" \
      --uri="https://run.googleapis.com/v2/projects/${PROJECT_ID}/locations/${REGION}/jobs/nowcast:run"
}
schedule nowcast-on-the-hour "0 13,14 * * *"
schedule nowcast-at-half-past "30 14,15,19,20,23 * * *"

# An email when no nowcast has succeeded for 20 hours. The longest gap in the timetable is
# 13.5 hours, so this means several failed runs in a row; a single one doesn't matter.
if [[ -z "$(gcloud monitoring policies list --filter='displayName="Nowcast has stopped"' --format='value(name)')" ]]; then
  read -r -p "Email addresses to tell when the nowcast stops working (spaces between): " -a ALERT_EMAILS
  [[ ${#ALERT_EMAILS[@]} -gt 0 ]] || { echo "Enter at least one address." >&2; exit 1; }
  CHANNELS=()
  for email in "${ALERT_EMAILS[@]}"; do
    CHANNELS+=("$(gcloud beta monitoring channels create --type=email --display-name="Nowcast alerts: $email" \
      --channel-labels="email_address=$email" --format='value(name)')")
  done
  cat > /tmp/nowcast-alert.json <<'EOF'
{
  "displayName": "Nowcast has stopped",
  "documentation": {
    "content": "No nowcast has fully succeeded for 20 hours, so outputgapnow.com may be out of date or missing the latest consumer sentiment. See Cloud Run > Jobs > nowcast > Logs, and docs/google-cloud.md in the repository."
  },
  "combiner": "OR",
  "conditions": [{
    "displayName": "No successful run in 20 hours",
    "conditionThreshold": {
      "filter": "resource.type = \"cloud_run_job\" AND resource.labels.job_name = \"nowcast\" AND metric.type = \"run.googleapis.com/job/completed_execution_count\" AND metric.labels.result = \"succeeded\"",
      "aggregations": [{"alignmentPeriod": "72000s", "perSeriesAligner": "ALIGN_SUM", "crossSeriesReducer": "REDUCE_SUM"}],
      "comparison": "COMPARISON_LT",
      "thresholdValue": 1,
      "duration": "60s",
      "evaluationMissingData": "EVALUATION_MISSING_DATA_ACTIVE"
    }
  }]
}
EOF
  gcloud monitoring policies create --policy-from-file=/tmp/nowcast-alert.json \
    --notification-channels="$(IFS=,; echo "${CHANNELS[*]}")" >/dev/null
fi

# Workload Identity Federation: only this GitHub repository may deploy
gcloud iam workload-identity-pools describe github --location=global >/dev/null 2>&1 || \
  gcloud iam workload-identity-pools create github --location=global --display-name="GitHub Actions"
gcloud iam workload-identity-pools providers describe github-nowcast --location=global \
  --workload-identity-pool=github >/dev/null 2>&1 || \
  gcloud iam workload-identity-pools providers create-oidc github-nowcast --location=global \
    --workload-identity-pool=github --issuer-uri="https://token.actions.githubusercontent.com" \
    --attribute-mapping="google.subject=assertion.sub,attribute.repository=assertion.repository" \
    --attribute-condition="assertion.repository=='${GITHUB_REPO}' && assertion.ref=='refs/heads/main'"
gcloud iam service-accounts add-iam-policy-binding "$DEPLOY_SA" --role=roles/iam.workloadIdentityUser \
  --member="principalSet://iam.googleapis.com/projects/${PROJECT_NUMBER}/locations/global/workloadIdentityPools/github/attribute.repository/${GITHUB_REPO}" >/dev/null

# Budgets, last: they need billing-account permissions (Billing Account
# Administrator, or Costs Manager + project Editor), which a project owner may
# not have, so a failure here is reported instead of stopping the script.
BUDGETS_DONE=true
BILLING_ACCOUNT="$(gcloud billing projects describe "$PROJECT_ID" --format='value(billingAccountName)')"
BILLING_ACCOUNT="${BILLING_ACCOUNT#billingAccounts/}"
[[ -n "$BILLING_ACCOUNT" ]] || { echo "Link a billing account to $PROJECT_ID first." >&2; exit 1; }
if CURRENCY="$(gcloud billing accounts describe "$BILLING_ACCOUNT" --format='value(currencyCode)' 2>/dev/null)" &&
   existing_budgets="$(gcloud billing budgets list --billing-account="$BILLING_ACCOUNT" --format='value(displayName)' 2>/dev/null)"; then
  echo "Budgets in ${CURRENCY}: Cloud Run spend cap ${SPEND_CAP}, project alerts at ${ALERT_BUDGET}."
  [[ "$CURRENCY" == AUD ]] || echo "NOTE: the billing account is not in AUD; set SPEND_CAP/ALERT_BUDGET in ${CURRENCY}." >&2
  if ! grep -qx "nowcast alerts" <<< "$existing_budgets"; then
    gcloud billing budgets create --billing-account="$BILLING_ACCOUNT" --display-name="nowcast alerts" \
      --budget-amount="${ALERT_BUDGET}${CURRENCY}" --filter-projects="projects/${PROJECT_ID}" \
      --calendar-period=month --threshold-rule=percent=0.5 --threshold-rule=percent=0.9 \
      --threshold-rule=percent=1.0 --threshold-rule=percent=1.0,basis=forecasted-spend >/dev/null || BUDGETS_DONE=false
  fi
  if ! grep -qx "nowcast cloud run spend cap" <<< "$existing_budgets"; then
    # Spend caps are set through the Budget API (spendCap); 152E-C115-5142 = Cloud Run
    curl --fail --silent --show-error -X POST -H "Authorization: Bearer $(gcloud auth print-access-token)" \
      -H "x-goog-user-project: ${PROJECT_ID}" -H "Content-Type: application/json" \
      "https://billingbudgets.googleapis.com/v1/billingAccounts/${BILLING_ACCOUNT}/budgets" \
      -d @- >/dev/null <<JSON || BUDGETS_DONE=false
{
  "displayName": "nowcast cloud run spend cap",
  "budgetFilter": {
    "projects": ["projects/${PROJECT_NUMBER}"],
    "services": ["services/152E-C115-5142"],
    "creditTypesTreatment": "EXCLUDE_ALL_CREDITS",
    "calendarPeriod": "MONTH"
  },
  "amount": {"specifiedAmount": {"currencyCode": "${CURRENCY}", "units": "${SPEND_CAP}"}},
  "thresholdRules": [{"thresholdPercent": 0.5}, {"thresholdPercent": 0.8}, {"thresholdPercent": 1.0}],
  "notificationsRule": {"enableProjectLevelRecipients": true},
  "spendCap": {"inputState": "CONFIGURED"}
}
JSON
  fi
else
  BUDGETS_DONE=false
fi

cat <<EOF

Done. Set these GitHub repository variables (Settings > Secrets and variables > Actions > Variables):
  GCP_PROJECT_ID   = ${PROJECT_ID}
  GCP_REGION       = ${REGION}
  GCP_WIF_PROVIDER = projects/${PROJECT_NUMBER}/locations/global/workloadIdentityPools/github/providers/github-nowcast
  GCP_DEPLOY_SA    = ${DEPLOY_SA}
  GCP_RUNTIME_SA   = ${RUNTIME_SA}

Add this deploy key to the output-gap-data repository, with "Allow write access" ticked
(Settings > Deploy keys). It is the public half, so it isn't secret:
  ${DATA_PUBLIC_KEY}

Then follow docs/google-cloud.md. Check both budgets under Billing > Budgets & alerts.
EOF
if [[ "$BUDGETS_DONE" != true ]]; then
  cat >&2 <<EOF

WARNING: the budgets were not created (this needs Billing Account Administrator,
or Costs Manager plus project Editor, on the billing account). Ask the billing
account's administrator to run this script again, or create them in the console
under Billing > Budgets & alerts:
  * "nowcast cloud run spend cap": this project, service Cloud Run, ${SPEND_CAP} a month,
    with "Spend cap" turned on;
  * "nowcast alerts": this project, all services, ${ALERT_BUDGET} a month, email alerts.
Everything else is set up, so deploying works in the meantime.
EOF
fi
