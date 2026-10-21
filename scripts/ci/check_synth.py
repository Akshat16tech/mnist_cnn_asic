#!/usr/bin/env python3
"""Pass/fail check for the CI synthesis run: lint errors 0, 2753 flip-flops, 11 SRAM macros, Yosys 0.46 (e97731b9).
Usage: python3 scripts/ci/check_synth.py RUN_DIR   (RUN_DIR = pnr/openlane/runs/<tag>)"""
import glob, json, re, sys

WANT_FLOPS, WANT_SRAM, WANT_YOSYS = 2753, 11, 'Yosys 0.46 (git sha1 e97731b9'
run = sys.argv[1] if len(sys.argv) > 1 else 'pnr/openlane/runs/ci_synth'
fails = []
lint = glob.glob(run + '/*-verilator-lint/*.log')
errs = sum(len(re.findall(r'^%Error', open(f, errors='replace').read(), re.M)) for f in lint)
print('lint logs %d, %%Error lines %d' % (len(lint), errs))
if not lint or errs: fails.append('lint')
st = glob.glob(run + '/*-yosys-synthesis/reports/stat.json')
if not st:
    fails.append('no stat.json')
else:
    cells = json.load(open(st[0]))['design']['num_cells_by_type']
    flops = sum(v for k, v in cells.items() if re.search(r'__df', k))
    sram = sum(v for k, v in cells.items() if 'sky130_sram' in k)
    for k in sorted(cells):
        if re.search(r'__df|sky130_sram', k): print('  %s %d' % (k, cells[k]))
    print('flops %d (want %d), SRAM macros %d (want %d)' % (flops, WANT_FLOPS, sram, WANT_SRAM))
    if flops != WANT_FLOPS: fails.append('flops')
    if sram != WANT_SRAM: fails.append('sram')
logs = glob.glob(run + '/*-yosys-synthesis/yosys-synthesis.log')
ver = re.search(r'Yosys [0-9.+]* \(git sha1 [0-9a-f]*', open(logs[0]).read()).group(0) if logs else 'none'
print('synthesis tool: %s' % ver)
if WANT_YOSYS not in ver: fails.append('yosys version')
print('RESULT ' + ('PASS' if not fails else 'FAIL: ' + ', '.join(fails)))
sys.exit(1 if fails else 0)
