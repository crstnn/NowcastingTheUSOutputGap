# The Cloud Run job (cloud_job.py). Compiles the model and checks it against MATLAB's
# saved answers, as bin/post_compile does on Heroku; if either fails, so does the deploy.
FROM python:3.12-slim AS model
RUN apt-get update && apt-get install -y --no-install-recommends gcc libc6-dev make
COPY c/ /c/
RUN make -C /c && python /c/test/check_gap_calc.py /c/gap_calc.so

FROM python:3.12-slim
# To push the files to the data repository
RUN apt-get update && apt-get install -y --no-install-recommends git openssh-client \
    && rm -rf /var/lib/apt/lists/*
WORKDIR /app
COPY requirements.txt .
# psycopg2 (Postgres) and gunicorn (the web server) are only for Heroku
RUN grep -vE '^(psycopg2|gunicorn)=' requirements.txt > /tmp/requirements.txt \
    && pip install --no-cache-dir -r /tmp/requirements.txt
COPY . .
COPY --from=model /c/gap_calc.so c/
RUN useradd --uid 10001 --no-create-home app
USER app
# yfinance keeps a small cache in the home folder
ENV HOME=/tmp PYTHONUNBUFFERED=1
CMD ["python", "cloud_job.py"]
