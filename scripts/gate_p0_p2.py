#!/usr/bin/env python3
"""Phase 0-2 exit gate: re-checks every exit line of phases 0, 1 and 2 at HEAD. Read-only."""
import subprocess as sp, re, glob
def sh(*a): return sp.run(a, capture_output=True, text=True).stdout
res = []
def chk(name, ok, detail=''):
    res.append(ok); print(('PASS ' if ok else 'FAIL ') + name + ('  | ' + detail if detail else ''))
chk('P0 git status clean', sh('git', 'status', '--porcelain').strip() == '')
hits = sp.run('grep -rlnE "/home/[A-Za-z0-9_.-]+/" rtl pnr syn scripts --exclude-dir=runs', shell=True, capture_output=True, text=True).stdout.split()
chk('P0.9 no absolute home paths in rtl pnr syn scripts', not hits, ' '.join(hits[:5]))
r = open('docs/RESULTS.md').read()
chk('P0 RESULTS.md describes current design', all(k in r for k in ('eleven', '027c3a48', 'd4b43f6', '7178e6d')) and '14,344-byte weight ROM' not in r)
bad = [l for l in sh('git', 'grep', '-n', r'99\.02', '--', ':!archive', ':!docs/evidence', ':!docs/history').splitlines()
       if 'REF-05' not in l and 'What I claimed' not in l and 're-measured: 99.03%' not in l]
chk('P0.7 no 99.02 stated as fact', not bad, ' ; '.join(bad[:3]))
wr = [p for p in sh('git', 'ls-files').split() if 'weight_rom' in p.lower()]
chk('P2 weight_rom only in history/evidence', all(p.startswith(('docs/history/', 'docs/evidence/')) for p in wr), ' '.join(wr))
chk('P2 no weight_rom.v under rtl/', not glob.glob('rtl/**/weight_rom.v', recursive=True))
nl = glob.glob('pnr/openlane/runs/p3_die2200_7178e6d/*-yosys-synthesis/mnist_cnn_top.nl.v')
n = sum(1 for l in open(nl[0]) if re.match(r'\s*sky130_sram_1kbyte', l)) if nl else -1
chk('P2 11 SRAM macros in final netlist', n == 11, str(n))
chk('P1 final netlist sha in netlist_sha256.csv', '027c3a48d3120f8fa2d6bbb331ca1cdc3a9c5017b78a80b716acbaec3da788f4' in open('forensics/netlist_sha256.csv').read())
s = open('docs/evidence/weights_sram_exit_2026-09-26/summary.txt').read()
chk('P1/P2 497/500 with misses 340 449 460 (exit summary)', '497' in s and all(m in s for m in ('340', '449', '460')))
d = open('docs/DECISIONS.md').read(); i = d.find('DEC-02'); sec = d[i:d.find('\n## ', i + 10)] if i >= 0 else ''
chk('P2.7 DEC-02 has result, no "pending"', bool(sec) and 'pending' not in sec.lower() and '497' in sec)
led = open('forensics/evidence_ledger.csv').read() + open('forensics/ledger.csv').read()
for p in ['docs/evidence/weight_reads_2026-09-25/summary.txt', 'docs/evidence/weights_sram_2026-09-26/src/waits_c1d66dd.log',
          'docs/evidence/weights_sram_2026-09-26/src/test_fc_run.log', 'docs/evidence/weights_sram_exit_2026-09-26/src/regression_500_d4b43f6.log',
          'docs/evidence/weights_sram_2026-09-26/summary.txt']:
    chk('R3 ledger has ' + p.split('docs/evidence/')[1], p in led)
chk('R3 P2.7 DECISIONS.md closure commit ef17b8c exists', sh('git', 'cat-file', '-t', 'ef17b8c').strip() == 'commit')
print('HEAD', sh('git', 'rev-parse', '--short', 'HEAD').strip(), '|', sum(res), 'of', len(res), 'PASS')
