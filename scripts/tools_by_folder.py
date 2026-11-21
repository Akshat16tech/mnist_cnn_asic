"""Rebuild docs/tools_by_folder.csv: for each evidence folder, the date it was added and every tool version its files state."""
import os, re, subprocess
pat = re.compile(r'(magic 8\.[0-9.]+|yosys 0\.[0-9+.]+|klayout 0\.[0-9.]+|verilator 5\.[0-9]+|openlane2?:? ?2\.[0-9.]+|netgen 1\.[0-9.]+|openroad [0-9a-f]{8})', re.I)
rows = ['folder,added,tools_stated']
for d in sorted(os.listdir('docs/evidence')):
    p = os.path.join('docs/evidence', d)
    if not os.path.isdir(p): continue
    added = subprocess.run(['git', 'log', '--diff-filter=A', '--format=%ad', '--date=short', '--', p], capture_output=True, text=True).stdout.split()
    found = set()
    for root, _, files in os.walk(p):
        for f in files:
            try: found.update(m.lower().rstrip('.') for m in pat.findall(open(os.path.join(root, f), errors='ignore').read()))
            except Exception: pass
    rows.append(f"{d},{added[-1] if added else 'untracked'},{' '.join(sorted(found)) or 'not stated'}")
open('docs/tools_by_folder.csv', 'w').write('\n'.join(rows) + '\n')
print(len(rows) - 1, 'folders,', sum('not stated' in r for r in rows), 'state no version')
