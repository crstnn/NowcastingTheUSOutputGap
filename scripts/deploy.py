"""Deploy a released version to Heroku from your own computer.

    python scripts/deploy.py 1.0.3            push tag v1.0.3 to Heroku with git (needs `heroku login`)
    python scripts/deploy.py 1.0.3 --github   start the "Deploy (Heroku)" workflow on GitHub instead (needs `gh`)
    python scripts/deploy.py 1.0.3 --dry-run  prepare everything but don't push

Does what .github/workflows/deploy.yml does: checks out the tag, writes VERSION, and
pushes it to Heroku, which compiles and checks the model (bin/post_compile). Then it
waits for /version to report the version. Use it to roll back too. Only released
versions (tags v<version>) can be deployed, so /version always names a real release.
Your working folder is not touched. Only the standard library is used.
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
REPO = 'crstnn/NowcastingTheUSOutputGapBE'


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
    ap.add_argument('version', help='released version, e.g. 1.0.3')
    mode = ap.add_mutually_exclusive_group()
    mode.add_argument('--github', action='store_true', help='run the Deploy workflow on GitHub instead')
    mode.add_argument('--dry-run', action='store_true', help="prepare but don't push")
    args = ap.parse_args()
    version = args.version.lstrip('v')
    if not re.fullmatch(r'\d+\.\d+\.\d+', version):
        sys.exit('Version must look like 1.2.3')
    tag = f'v{version}'

    if args.github:
        if not shutil.which('gh'):
            sys.exit('Needs the GitHub CLI (gh), logged in with `gh auth login`.')
        subprocess.run(['gh', 'workflow', 'run', 'deploy.yml', '--repo', REPO, '-f', f'version={version}'], check=True)
        time.sleep(5)  # let GitHub register the run
        run_id = subprocess.run(['gh', 'run', 'list', '--repo', REPO, '--workflow', 'deploy.yml', '--event',
                                 'workflow_dispatch', '--limit', '1', '--json', 'databaseId', '-q', '.[0].databaseId'],
                                capture_output=True, text=True, check=True).stdout.strip()
        print(f'Started on GitHub: https://github.com/{REPO}/actions/runs/{run_id}')
        # Wait for the run itself: /version alone can't tell a redeploy of the live version apart
        if subprocess.run(['gh', 'run', 'watch', run_id, '--repo', REPO, '--exit-status']).returncode != 0:
            print('The deploy workflow failed; the site is still on the previous version.', file=sys.stderr)
            return 1
        return wait_for(version)

    git('fetch', '--quiet', '--tags', 'origin')
    if not git('tag', '--list', tag, capture=True):
        sys.exit(f'No release {tag}. Released versions: '
                 + ' '.join(git('tag', '--list', 'v*', '--sort=-v:refname', capture=True).split()[:5]))

    work = tempfile.mkdtemp(prefix='deploy-')
    try:
        git('worktree', 'add', '--quiet', '--detach', work, tag)
        with open(os.path.join(work, 'VERSION'), 'w', newline='\n') as f:
            f.write(version + '\n')
        git('add', '-f', 'VERSION', cwd=work)
        git('-c', 'user.name=deploy', '-c', 'user.email=deploy@localhost',
            'commit', '--quiet', '-m', f'chore(release): {version}', cwd=work)
        target = f'https://git.heroku.com/{APP}.git'
        if args.dry_run:
            print(f'Dry run: would push {tag} (+ VERSION {version}) to {target}')
            return 0
        print(f'Pushing {tag} to Heroku; the build log follows (compiling and checking the model)...')
        # --force so that rolling back to an older version is accepted too
        if subprocess.run(['git', 'push', '--force', target, 'HEAD:refs/heads/main'], cwd=work).returncode != 0:
            sys.exit('Push to Heroku failed. Are you logged in (`heroku login`)? '
                     'If the build failed, the site is still on the previous version.')
    finally:
        subprocess.run(['git', 'worktree', 'remove', '--force', work], cwd=ROOT, capture_output=True)
        shutil.rmtree(work, ignore_errors=True)
    return wait_for(version)


if __name__ == '__main__':
    sys.exit(main())
