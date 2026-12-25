"""Deploy a released server version to Heroku. The one deploy script: run by hand, and by
.github/workflows/deploy-server.yml after each release.

    python scripts/deploy.py 1.0.9            deploy (or roll back to) server-v1.0.9
    python scripts/deploy.py 1.0.9 --dry-run  prepare everything but don't push

Checks out the tag in a temporary folder (your working folder is not touched), writes
VERSION and pushes the server/ folder to Heroku, which compiles and checks the model (bin/post_compile).
Then waits for /version to report the version. Only released versions (tags server-v<version>)
can be deployed, so /version always names a real release.

Heroku login: your own `heroku login` when run by hand; in GitHub Actions the
HEROKU_API_KEY secret. Only the standard library is used.
"""
import argparse
import os
import re
import shutil
import subprocess
import sys
import tempfile
import time
import urllib.request

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
APP = os.environ.get('HEROKU_APP', 'nowcasting-the-us-output-gap')


def git(*args, cwd=ROOT, capture=False):
    print('$ git ' + ' '.join(args), flush=True)
    result = subprocess.run(['git', *args], cwd=cwd, text=True, capture_output=capture)
    if result.returncode != 0:
        if capture:
            print(result.stdout + result.stderr, file=sys.stderr)
        sys.exit(f'git {args[0]} failed')
    return result.stdout.strip() if capture else ''


def live_version():
    try:
        with urllib.request.urlopen(f'https://{APP}.herokuapp.com/version', timeout=10) as r:
            return r.read().decode()
    except OSError:
        return ''


def wait_for(version):
    print(f'Waiting for https://{APP}.herokuapp.com/version to report {version}...', flush=True)
    for _ in range(30):
        if f'"version":"{version}"' in live_version().replace(' ', ''):
            print(f'Deployed {version}.')
            return 0
        time.sleep(10)
    print(f'/version did not report {version} (last answer: {live_version() or "none"})', file=sys.stderr)
    return 1


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('version', help='released version, e.g. 1.0.9')
    ap.add_argument('--dry-run', action='store_true', help="prepare but don't push")
    args = ap.parse_args()
    version = args.version.lstrip('v')
    if not re.fullmatch(r'\d+\.\d+\.\d+', version):
        sys.exit('Version must look like 1.2.3')
    if tuple(map(int, version.split('.'))) < (1, 0, 8):
        sys.exit('Versions before 1.0.8 cannot be deployed: they had the FRED key in the code, which was removed.')
    tag = f'server-v{version}'

    git('fetch', '--quiet', '--tags', 'origin')
    if not git('tag', '--list', tag, capture=True):
        sys.exit(f'No release {tag}. Released versions: '
                 + ' '.join(git('tag', '--list', 'server-v*', '--sort=-v:refname', capture=True).split()[:5]))

    url = f'https://git.heroku.com/{APP}.git'
    key = os.environ.get('HEROKU_API_KEY')
    target = url.replace('https://', f'https://heroku:{key}@') if key else url  # never printed

    work = tempfile.mkdtemp(prefix='deploy-')
    try:
        git('worktree', 'add', '--quiet', '--detach', work, tag)
        with open(os.path.join(work, 'server', 'VERSION'), 'w', newline='\n') as f:
            f.write(version + '\n')
        git('add', '-f', 'server/VERSION', cwd=work)
        # A commit holding just the server/ folder, so Heroku finds the app at its root
        tree = git('write-tree', '--prefix=server/', cwd=work, capture=True)
        commit = git('-c', 'user.name=deploy', '-c', 'user.email=deploy@localhost',
                     'commit-tree', tree, '-m', f'server {version}', cwd=work, capture=True)
        if args.dry_run:
            print(f'Dry run: would push server/ of {tag} (+ VERSION {version}) as {commit[:7]} to {url}')
            return 0
        print(f'Pushing {tag} to {url}; the Heroku build log follows (compiling and checking the model)...',
              flush=True)
        # --force so that rolling back to an older version is accepted too
        if subprocess.run(['git', 'push', '--force', target, f'{commit}:refs/heads/main'], cwd=work).returncode != 0:
            sys.exit('Push to Heroku failed. Are you logged in (`heroku login`)? '
                     'If the build failed, the site is still on the previous version.')
    finally:
        subprocess.run(['git', 'worktree', 'remove', '--force', work], cwd=ROOT, capture_output=True)
        shutil.rmtree(work, ignore_errors=True)
    return wait_for(version)


if __name__ == '__main__':
    sys.exit(main())
