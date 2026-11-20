# Compare installed Python packages with a pinned lock file; exit 1 on any missing or different version.
# usage: python3 scripts/check_python_env.py requirements.lock
import sys, importlib.metadata as md
bad = 0; n = 0
for line in open(sys.argv[1]):
    line = line.split('#', 1)[0].strip()
    if not line: continue
    name, want = line.split('==', 1); n += 1
    try: have = md.version(name)
    except md.PackageNotFoundError: have = None
    ok = have == want
    if not ok: bad += 1
    print('%-26s want %-14s have %-14s %s' % (name, want, have or 'missing', 'OK' if ok else 'DIFFERENT'))
print('%d of %d pinned packages match' % (n - bad, n))
sys.exit(1 if bad else 0)
