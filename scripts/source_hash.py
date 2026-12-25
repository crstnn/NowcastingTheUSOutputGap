"""Check that server/c/generated was regenerated from the current MATLAB code.

    python scripts/source_hash.py           exit 1 if any .m file listed in
                                            server/c/generated/SOURCE_HASH changed

build_codegen.m writes SOURCE_HASH: "sha256 <hex>" followed by the .m files
Coder compiled (paths from the repository root). The hash runs over each
path + newline, then the file's bytes with CRLF turned into LF, in listed order.
"""
import hashlib
import os
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
RECORD = os.path.join(ROOT, 'server', 'c', 'generated', 'SOURCE_HASH')


def source_hash(paths):
    h = hashlib.sha256()
    for rel in paths:
        h.update((rel + '\n').encode('utf-8'))
        with open(os.path.join(ROOT, rel), 'rb') as f:
            h.update(f.read().replace(b'\r\n', b'\n'))
    return h.hexdigest()


def main():
    if not os.path.exists(RECORD):
        print('server/c/generated/SOURCE_HASH is missing: run update_model in MATLAB.')
        return 1
    with open(RECORD) as f:
        lines = [line.strip() for line in f if line.strip()]
    recorded, paths = lines[0].split()[1], lines[1:]
    missing = [p for p in paths if not os.path.exists(os.path.join(ROOT, p))]
    if missing:
        print('Files the C was generated from no longer exist: ' + ', '.join(missing))
    elif source_hash(paths) == recorded:
        print(f'server/c/generated is up to date with its {len(paths)} MATLAB files.')
        return 0
    print('The MATLAB code changed since server/c/generated was made: run update_model '
          '(or python scripts/codegen.py) and commit server/c/generated and server/c/test.')
    return 1


if __name__ == '__main__':
    sys.exit(main())
