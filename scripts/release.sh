#!/usr/bin/env bash
# Release main if anything releasable was merged since the last tag: bump
# VERSION, prepend CHANGELOG.md, make ONE "chore(release): <version>" commit,
# tag it v<version>, push both, and publish a GitHub release. Run by
# .github/workflows/release.yml on every push to main; that workflow then checks
# and deploys the tagged commit to Heroku.
#
#   scripts/release.sh --dry-run   show what would be released (safe locally)
#
# Bump from conventional commit messages since the last tag:
#   breaking ("type!:" or a "BREAKING CHANGE:" footer) -> major
#   feat -> minor;  fix, perf, refactor, build -> patch;  anything else -> none
# (refactor and build count because they can change what runs, e.g. the
# regenerated model C code or a dependency update.)
set -euo pipefail

DRY_RUN=false
[[ "${1:-}" == "--dry-run" ]] && DRY_RUN=true
cd "$(git rev-parse --show-toplevel)"
export NO_COLOR=1

cliff() {
  if command -v git-cliff > /dev/null; then git-cliff "$@" 2> /dev/null
  else pipx run git-cliff "$@" 2> /dev/null; fi
}

# Full messages on stdin, each terminated by a NUL byte. Prints major|minor|patch|none.
bump_level() {
  local level=0 msg subject  # 0 none, 1 patch, 2 minor, 3 major
  while IFS= read -r -d '' msg; do
    msg="${msg#$'\n'}"  # git log puts a newline before every commit after the first
    subject="${msg%%$'\n'*}"
    if [[ "$subject" =~ ^chore\(release\): ]]; then
      continue
    elif [[ "$subject" =~ ^[a-z]+(\([^\)]*\))?!: ]] || grep -qE '^BREAKING[ -]CHANGE:' <<< "$msg"; then
      level=3; break
    elif [[ "$subject" =~ ^feat(\([^\)]*\))?: ]]; then
      (( level < 2 )) && level=2
    elif [[ "$subject" =~ ^(fix|perf|refactor|build)(\([^\)]*\))?: ]]; then
      (( level < 1 )) && level=1
    fi
  done
  local names=(none patch minor major)
  echo "${names[$level]}"
}

next_version() {  # <version> <major|minor|patch>
  local major minor patch
  IFS=. read -r major minor patch <<< "$1"
  case "$2" in
    major) echo "$((major + 1)).0.0" ;;
    minor) echo "$major.$((minor + 1)).0" ;;
    patch) echo "$major.$minor.$((patch + 1))" ;;
  esac
}

# Lets the bump rules be tested without a repository: echo msgs | release.sh --bump-level
if [[ "${1:-}" == "--bump-level" ]]; then bump_level; exit 0; fi

if ! $DRY_RUN; then
  git fetch --quiet --tags origin main
  if [[ "$(git rev-parse HEAD)" != "$(git rev-parse origin/main)" ]]; then
    echo "main has moved on since this run started; the newer run will release it."
    exit 0
  fi
fi

last_tag="$(git tag --list 'v[0-9]*' --sort=-v:refname --merged HEAD | head -n1)"
current="$(tr -d '[:space:]' < VERSION)"
if [[ -z "$last_tag" ]]; then
  version="$current"  # first release: ship the version already in the file
  echo "First release: $version"
else
  level="$(git log --format='%B%x00' "$last_tag..HEAD" | bump_level)"
  if [[ "$level" == none ]]; then
    echo "Nothing to release since $last_tag."
    exit 0
  fi
  version="$(next_version "${last_tag#v}" "$level")"
  echo "$level bump: ${last_tag#v} -> $version"
fi

tag="v$version"
notes="$(cliff --unreleased --tag "$tag" --strip all)"
if $DRY_RUN; then
  printf '%s\n' "$notes"
  exit 0
fi

printf '%s\n' "$version" > VERSION
{ echo "# Changelog"; echo; echo "$notes"
  [[ -f CHANGELOG.md ]] && tail -n +2 CHANGELOG.md; } > CHANGELOG.md.new
mv CHANGELOG.md.new CHANGELOG.md
git add VERSION CHANGELOG.md
git commit --quiet -m "chore(release): $version"
git tag "$tag"
# Atomic: the commit and the tag land together, or neither does.
git push --atomic origin HEAD:main "$tag"

notes_file="$(mktemp)"
printf '%s\n' "$notes" > "$notes_file"
gh release create "$tag" --title "$version" --notes-file "$notes_file" --verify-tag
rm -f "$notes_file"

[[ -n "${GITHUB_OUTPUT:-}" ]] && echo "version=$version" >> "$GITHUB_OUTPUT"
echo "Released $version"
