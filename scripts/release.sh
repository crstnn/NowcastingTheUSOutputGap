#!/usr/bin/env bash
# Release each half of the repository that changed since its own last tag:
#   server/ -> tag server-v<version>, deployed to Google Cloud
#   web/    -> tag web-v<version>, deployed to GitHub Pages
# For each, tag the merged commit and publish a GitHub release with the notes. Tags
# only: nothing is committed to main. Run by .github/workflows/release.yml on every
# push to main; that workflow then checks and deploys what was tagged.
#
#   scripts/release.sh --dry-run   show what would be released (safe locally)
#
# Bump from the conventional commits that touched the folder since its last tag:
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

for name in server web; do
  last_tag="$(git tag --list "$name-v[0-9]*" --sort=-v:refname --merged HEAD | head -n1)"
  if [[ -z "$last_tag" ]]; then
    version="1.0.0"
    echo "$name: first release, $version"
  else
    level="$(git log --format='%B%x00' "$last_tag..HEAD" -- "$name" | bump_level)"
    if [[ "$level" == none ]]; then
      echo "$name: nothing to release since $last_tag"
      continue
    fi
    version="$(next_version "${last_tag#"$name"-v}" "$level")"
    echo "$name: $level bump, ${last_tag#"$name"-v} -> $version"
  fi

  tag="$name-v$version"
  notes="$(cliff --include-path "$name/**" --tag-pattern "^$name-v" --unreleased --tag "$tag" --strip all)"
  if $DRY_RUN; then
    printf '%s\n\n' "$notes"
    continue
  fi

  git tag "$tag"
  git push origin "$tag"
  gh release create "$tag" --title "$name $version" --notes "$notes" --verify-tag
  if [[ -n "${GITHUB_OUTPUT:-}" ]]; then echo "$name=$version" >> "$GITHUB_OUTPUT"; fi
  echo "Released $name $version"
done
