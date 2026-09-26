#!/usr/bin/env python3
"""Phase 3 exit gate: checks every phase 3 exit at HEAD. Read-only."""
import subprocess as sp, json, glob, re
def sh(*a): return sp.run(a, capture_output=True, text=True).stdout
res = []
def chk(name, ok, detail=''):
    res.append(ok); print(('PASS ' if ok else 'FAIL ') + name + ('  | ' + detail if detail else ''))
chk('clean tree', sh('git', 'status', '--porcelain').strip() == '')
c10 = open('docs/evidence/floorplan_2026-09-26/src/chain10.log').read()
chk('GRT overflow 0 (chain10)', bool(re.search(r'GRT Total .*\s0 /\s+0 /\s+0', c10)))
m = re.search(r'\(([\d.]+)% of demand\)', c10); chk('long nets below 15% of demand', bool(m) and float(m.group(1)) < 15, m.group(1) if m else '')
chk('antenna after repair recorded', 'antenna__violating__nets' in c10 and 'antenna_diodes_count' in c10)
chk('PDN-0110 0 (chain10)', 'PDN-0110 warnings: 0' in c10)
chk('winner config unchanged since 7178e6d', sp.run(['git', 'diff', '--quiet', '7178e6d', 'HEAD', '--', 'pnr/openlane/config_w11_die2200_fn.json']).returncode == 0)
r = json.load(open('pnr/openlane/runs/p3_die2200_7178e6d/resolved.json'))
chk('layer adjustments 0.99/0.3', r.get('GRT_LAYER_ADJUSTMENTS') == [0.99, 0.3, 0.3, 0.3, 0.3, 0.3])
chk('tap-cell distance 13', r.get('FP_TAPCELL_DIST') == 13)
chk('heuristic diodes off, antenna repair on', r.get('RUN_HEURISTIC_DIODE_INSERTION') is False and r.get('RUN_ANTENNA_REPAIR') is True)
chk('MACROS 11 instances, no MACRO_PLACEMENT_CFG', sum(len(v.get('instances', {})) for v in (r.get('MACROS') or {}).values()) == 11 and not r.get('MACRO_PLACEMENT_CFG'))
led = [l.split(',')[0] for l in open('forensics/ledger.csv')]
runs = ['fp_base_707e3eb', 'sw_ctrl_d63dda5', 'sw_d55_d63dda5', 'sw_d40_d63dda5', 'sw_die2400_2481a71', 'sw_die2600_2481a71', 'sw_die2800_15e10e6',
        'w11_die2600_fn_0a94311', 'w11_die2600_n_0a94311', 'w11gr_die2600_fn_0a94311', 'w11_die2200_fn_38b63d5', 'w11_die2300_fn_38b63d5',
        'w11_die2400_fn_38b63d5', 'w11gr_die2200_fn_38b63d5', 'p3_die2200_877d835', 'p3_die2100_ring_fn_7fb0814', 'p3_die2100_grid_n_7fb0814',
        'p3_die2200_7178e6d', 'p3_die2200_rsz_8e8feb4']
miss = [x for x in runs if x not in led]; chk('every sweep run in the ledger (' + str(len(runs)) + ')', not miss, ' '.join(miss))
tr = sh('git', 'ls-files').split()
chk('density maps tracked (3)', len([p for p in tr if p.startswith('docs/evidence/floorplan_2026-09-26/guide_density_') and p.endswith('.png')]) == 3)
chk('closure diary tracked with phase 3 entry', 'docs/CLOSURE_DIARY.md' in tr and '## Phase 3' in open('docs/CLOSURE_DIARY.md').read())
chk('slew open issue recorded', 'docs/evidence/floorplan_2026-09-26/sram_slew_open_issue.md' in tr)
print('HEAD', sh('git', 'rev-parse', '--short', 'HEAD').strip(), '|', sum(res), 'of', len(res), 'PASS')
