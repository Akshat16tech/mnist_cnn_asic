"""Usage: python3 scripts/flow/gen_sdc.py <commit of the files being rewritten>
Rewrite the comments of syn/constraints.sdc and syn/constraints_pnr.sdc.
Live lines (every non-blank line that does not start with #) are copied verbatim,
in order; only comments and blank lines change. The full old text of both files
goes to docs/history/SDC_HISTORY.md. Refuses to write unless, for each file, the new
file's live lines equal the old file's live lines exactly.
Run from the repo root."""
import hashlib, re, sys, pathlib
CA = sys.argv[1]

def live(text):
    return [l for l in text.split('\n') if l.strip() and not l.lstrip().startswith('#')]

HEAD = {
 'syn/constraints.sdc': [
  '# constraints.sdc: signoff SDC for mnist_cnn_top (SIGNOFF_SDC_FILE in pnr/openlane/config.json).',
  '# syn/constraints_pnr.sdc is the PnR copy (PNR_SDC_FILE). The two differ only in',
  '# set_max_transition and set_max_fanout.',
  '# Why each value: docs/CONSTRAINTS.md. Full text of this file before 2026-10-08: docs/history/SDC_HISTORY.md.'],
 'syn/constraints_pnr.sdc': [
  '# constraints_pnr.sdc: PnR SDC for mnist_cnn_top (PNR_SDC_FILE in pnr/openlane/config.json).',
  '# syn/constraints.sdc is the signoff copy (SIGNOFF_SDC_FILE). The two differ only in',
  '# set_max_transition and set_max_fanout, which are tighter here.',
  '# Why each value: docs/CONSTRAINTS.md. Full text of this file before 2026-10-08: docs/history/SDC_HISTORY.md.'],
}
# (anchor regex matched against the first live line of a section, comment lines)
SECTIONS = [
 (r'^create_clock ', ['# Clock: 19 ns, chosen from the period sweep at 18, 19 and 20 ns (docs/evidence/period_sweep_2026-10-08)',
                      '# and signed off on p63_19ns_eco. CLOCK_PERIOD in pnr/openlane/config.json must match.']),
 (r'^set_input_delay -max .*s_awaddr', ['# AXI inputs: -max 6.0 ns, a cross-block budget kept from the 30 ns design (20 percent there,',
                      '# 31.6 percent of 19 ns); input paths are the worst setup group at 19 ns.',
                      '# -min 0.3 ns: the earliest a synchronous master output can change (DEBUG_JOURNAL D-012).']),
 (r'^set_output_delay -max ', ['# Outputs: -max 6.0 ns; -min 0.0 asserts no external hold requirement.']),
 (r'^set_input_delay -max .*get_ports rst', ['# rst: asserted asynchronously (u_rst_sync set pin), released through the 2-flop synchronizer.',
                      '# It carries the same input delays as the AXI inputs so every input is constrained, and a',
                      '# false path because the asynchronous arc is not a timing path.']),
 (r'^proc assert_nonempty', ['# assert_nonempty stops the run when a constraint binds to zero objects (REF-02: three',
                      '# exceptions once matched nothing for a whole run). Defined inline because read_sdc',
                      '# leaves [info script] empty, so a path relative to this file cannot be resolved.']),
 (r'^set_driving_cell ', ['# Input drive: inv_2 on the data inputs; clk gets the same 0.15 ns edge as',
                      '# set_clock_transition (LIM-20). Output load 0.05 pF.']),
 (r'^set_max_transition ', None),  # per-file text below
 (r'^set_timing_derate ', ['# Full OCV as in OpenLane base.sdc: 5 percent early and late on clock and data paths, cell',
                      '# and net delays; CRPR on (docs/evidence/sdc_derate_n2_2026-09-29).']),
]
DRV = {'syn/constraints.sdc': ['# Signoff design-rule limits.'],
       'syn/constraints_pnr.sdc': ['# PnR design-rule limits, tighter than signoff (LIM-20, LIM-22).']}

def build(path, old):
    L = live(old)
    out = HEAD[path] + ['']
    used = {}
    for i, l in enumerate(L):
        for k, (rx, com) in enumerate(SECTIONS):
            if k not in used and re.search(rx, l):
                used[k] = i
                if out[-1] != '': out.append('')
                out += (com if com is not None else DRV[path])
                break
        out.append(l)
    missing = [SECTIONS[k][0] for k in range(len(SECTIONS)) if k not in used]
    return '\n'.join(out) + '\n', missing

def main():
    r = pathlib.Path('.')
    errs, new, olds = [], {}, {}
    if (r / 'docs/history/SDC_HISTORY.md').exists():
        print('NOTHING WRITTEN: docs/history/SDC_HISTORY.md already exists (already run?)'); sys.exit(1)
    for p in HEAD:
        old = (r / p).read_text(); olds[p] = old
        txt, missing = build(p, old)
        if missing: errs.append(f'{p}: anchors not found: {missing}')
        if live(txt) != live(old): errs.append(f'{p}: live lines differ after rewrite')
        if any(l.rstrip().endswith('\\') for l in txt.split('\n') if l.lstrip().startswith('#')):
            errs.append(f'{p}: a new comment line ends in a backslash')
        new[p] = txt
    if errs:
        print('NOTHING WRITTEN:'); [print('  ' + e) for e in errs]; sys.exit(1)
    hist = ['# SDC history', '',
            'Full text of the two SDC files as they stood at commit %s (period set to 19 ns, the signed-off' % CA,
            'run p63_19ns_eco), moved here on 2026-10-08 when their comments were shortened. The live lines did not',
            'change: both files, with comments and blank lines removed, are identical before and after.', '']
    for p in HEAD:
        h = hashlib.sha256(olds[p].encode()).hexdigest()
        hist += [f'## {p}', '', f'sha256 before: {h}', f'sha256 after:  {hashlib.sha256(new[p].encode()).hexdigest()}', '',
                 '```tcl', olds[p].rstrip('\n'), '```', '']
    (r / 'docs/history/SDC_HISTORY.md').write_text('\n'.join(hist))
    for p in HEAD:
        (r / p).write_text(new[p])
        print(f'{p}: {len(olds[p].splitlines())} -> {len(new[p].splitlines())} lines; live lines identical ({len(live(new[p]))})')
    print('docs/history/SDC_HISTORY.md written with both old files verbatim and old/new sha256')
main()
