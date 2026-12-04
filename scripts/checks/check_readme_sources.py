#!/usr/bin/env python3
"""Check that every number on a README line that cites a tracked file appears in that file.

Usage: python3 scripts/checks/check_readme_sources.py [README.md]

Thousands separators are ignored and version strings (2.3.10) are skipped. A number
that is arithmetic on sourced values is declared on the same line in an HTML comment,
<!-- derived: VALUE = formula -->. Exits 1 if any number is neither found in a cited
file nor declared derived, or if a cited path is not tracked in git.
"""
import re, subprocess, sys

PATH = r'(?:docs|scripts|forensics)/[A-Za-z0-9_./-]+'

def main():
    f = sys.argv[1] if len(sys.argv) > 1 else 'README.md'
    tracked = set(subprocess.run(['git', 'ls-files'], capture_output=True, text=True).stdout.split())
    chk = found = derived = 0
    bad = []
    for n, line in enumerate(open(f), 1):
        paths = [p.rstrip('.)') for p in re.findall(PATH, line)]
        if not paths:
            continue
        dec = {m.replace(',', '').rstrip('%') for c in re.findall(r'<!--\s*derived:(.*?)-->', line) for m in re.findall(r'([\d][\d,.]*%?)\s*=', c)}
        text = ''
        for p in paths:
            files = [x for x in tracked if x == p or x.startswith(p.rstrip('/') + '/')]
            if not files:
                bad.append(f'line {n}: cited path not tracked: {p}')
            for x in files:
                try:
                    text += open(x, errors='replace').read().replace(',', '') + '\n'
                except IsADirectoryError:
                    pass
        body = re.sub(r'\d+\.\d+\.\d+', '', re.sub(PATH, '', re.sub(r'<!--.*?-->', '', line)))
        for num in re.findall(r'(?<![\w.])\d[\d,]*(?:\.\d+)?%?', body):
            v = num.replace(',', '').rstrip('%')
            chk += 1
            if v in text:
                found += 1
            elif v in dec:
                derived += 1
            else:
                bad.append(f'line {n}: {num} not in {paths} and not declared derived')
    print(f'{f}: {chk} numbers on cited lines; {found} found in sources, {derived} declared derived, {len(bad)} problems')
    for b in bad:
        print('  ', b)
    sys.exit(1 if bad else 0)

if __name__ == '__main__':
    main()
