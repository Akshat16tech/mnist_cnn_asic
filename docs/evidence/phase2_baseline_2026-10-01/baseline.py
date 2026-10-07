"""Phase 2.1 baseline table, built only from committed files (no tools run).
Run from the repo root of the phase2 worktree. Writes
docs/evidence/phase2_baseline_2026-10-01/baseline.md and prints it."""
import json, re, pathlib, hashlib, subprocess
E = 'docs/evidence/'
HS = E + 'n14_n15_synthesis_2026-09-29/n15_hier_stat.txt'
ST = E + 'signoff_checks_eco2_2026-09-30/packB/sta_table.txt'
MJ = E + 'signoff_run10_eco_2026-09-30/eco2_metrics.json'
MP = E + 'clock_period_eco2_2026-09-30/min_period_table.txt'
OUT = pathlib.Path(E + 'phase2_baseline_2026-10-01/baseline.md')

def sha(p): return hashlib.sha256(pathlib.Path(p).read_bytes()).hexdigest()[:16]
head = subprocess.run(['git', 'rev-parse', '--short', 'HEAD'], capture_output=True, text=True).stdout.strip()
L = ['# Phase 2 baseline (before the address-generation rewrite)', '',
     f'Built on 2026-10-01 at commit {head} from committed files only; no tool was run.', '']

# 1 per-module area, hierarchical synthesis (n15)
t = pathlib.Path(HS).read_text()
areas = [(n.lstrip('\\$'), v) for n, v in re.findall(r"Chip area for module '(.+)': ([\d.]+)\s*$", t, re.M)]
top = float(re.search(r"Chip area for top module '\\?[^']+': ([\d.]+)", t).group(1))
L += ['## Area per module (hierarchical synthesis, plain synth + abc on the TT library)', '',
      f'Source: `{HS}` (sha256 {sha(HS)}). Totals differ from the OpenLane flow; use the shares and',
      'before/after with the same script, not the absolute numbers.', '',
      '| module | area um2 | share of top |', '|---|---:|---:|']
for name, a in areas:
    if 'conv_engine' in name: name = 'conv_engine (KERNEL=3)'
    a = float(a)
    L.append(f'| {name} | {a:,.1f} | {100 * a / top:.1f}% |')
L += [f'| **top total (design hierarchy)** | {top:,.1f} | 100% |', '',
      'mac_unit appears once in the list but is instantiated 5 times (4 conv lanes + 1 FC).', '']

# 2 worst slack per corner (standalone STA = flow)
L += ['## Worst slack per corner, signoff database so_ef854d9_eco2', '',
      f'Source: `{ST}` (sha256 {sha(ST)}).', '', '```'] + pathlib.Path(ST).read_text().rstrip().split('\n') + ['```', '']

# 3 minimum period and limiter
mp = pathlib.Path(MP).read_text()
L += ['## Minimum period and limiting path (DEC-01)', '',
      f'Source: `{MP}` (sha256 {sha(MP)}).', '', '```'] + mp.rstrip().split('\n')[:40] + ['```', '']

# 4 repair buffers and cell counts
m = json.load(open(MJ))
keys = ['design__instance__count__stdcell', 'design__instance__count__class:timing_repair_buffer',
        'design__instance__count__hold_buffer', 'design__instance__count__setup_buffer',
        'design__instance__count__class:buffer', 'design__instance__count__class:inverter',
        'design__instance__count__class:multi_input_combinational_cell',
        'design__instance__count__class:sequential_cell',
        'design__instance__area__stdcell', 'design__instance__area__macros']
L += ['## Cell counts and repair buffers, so_ef854d9_eco2', '',
      f'Source: `{MJ}` (sha256 {sha(MJ)}).', '', '| metric | value |', '|---|---:|']
for k in keys:
    L.append(f'| {k} | {m[k]:,} |' if isinstance(m[k], int) else f'| {k} | {m[k]:,.0f} |')
L.append(f'| timing repair buffers / std cells | {100 * m[keys[1]] / m[keys[0]]:.1f}% |')
L.append('')

# 5 the expressions Phase 2 replaces, quoted from the RTL at this commit
targets = [('rtl/control/fsm_controller.v', r'wire \[12:0\] c[12]_base'),
           ('rtl/control/fsm_controller.v', r'pool_(row_stride2|base|row1_stride) *='),
           ('rtl/control/fsm_controller.v', r'\+ pool_(col|row)_stride2 \*'),
           ('rtl/control/fsm_controller.v', r'product *= x_ext \* mult_ext|reg signed \[63:0\] (x_ext|mult_ext|product)'),
           ('rtl/control/fsm_controller.v', r'requant_relu_clip\(conv_out|requant_relu_clip\(fc_out'),
           ('rtl/conv/conv_engine.v', r'chan_cnt\s*\*|\(chan_cnt \+ 4\'d1\) \*')]
L += ['## Expressions the rewrite targets (quoted at this commit)', '', '| file:line | text |', '|---|---|']
for f, rx in targets:
    for i, line in enumerate(pathlib.Path(f).read_text().split('\n'), 1):
        if re.search(rx, line):
            L.append(f'| {f}:{i} | `{line.strip()[:150]}` |')
L.append('')
OUT.parent.mkdir(parents=True, exist_ok=True)
OUT.write_text('\n'.join(L))
print('\n'.join(L))
