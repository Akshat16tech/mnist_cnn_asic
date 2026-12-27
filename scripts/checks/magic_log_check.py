#!/usr/bin/env python3
"""Fail a run if any Magic error line falls outside the allowlist of known vendor SRAM GDS messages.

Usage: python3 scripts/checks/magic_log_check.py RUN_DIR [RUN_DIR ...]

Reads every log in each run's *magic* step folders. An error line starts with "Error" or
contains "Calma output error". The allowlist is the complete set Magic printed when reading
the whole vendor SRAM GDS (get_bbox.log of run so_013c252, 310 lines): 21 (SRAM cell,
contact cell) pairs placed twice at the same position, 18 (bitcell, layer) combinations on
5 layers Magic does not map, and Magic's error-limit notice. See LIM-11 in docs/DECISIONS.md.
Exits 1 if any line is not allowed, if a run folder has no Magic log, or if no folder is given.
"""
import glob, os, re, sys

S = 'sky130_sram_1kbyte_1rw1r_8x1024_8_'
DUP = {('row_cap_array', 7), ('row_cap_array_0', 7), ('delay_chain', 7), ('delay_chain', 14), ('delay_chain', 19),
       ('hierarchical_predecode3x8_0', 7), ('hierarchical_predecode3x8_0', 14), ('hierarchical_predecode3x8_0', 19),
       ('control_logic_rw', 7), ('control_logic_rw', 14), ('control_logic_rw', 19), ('control_logic_r', 7), ('control_logic_r', 14),
       ('control_logic_r', 19), ('row_addr_dff', 7), ('row_addr_dff', 14), ('row_addr_dff', 19), ('write_mask_and_array', 14),
       ('dff_buf_array', 7), ('dff_buf_array', 14), ('dff_buf_array', 19)}
B = 'sky130_fd_bd_sram__openram_'
LAY = {(c, l) for c in ('dp_cell', 'dp_cell_dummy', 'dp_cell_replica') for l in ('22/21', '22/22', '235/0', '33/42', '33/43')} | {('dp_cell_cap_row', l) for l in ('22/21', '33/42', '33/43')}
RX_DUP = re.compile(r'^Error while reading cell "' + S + r'(\w+)" \(byte position \d+\): Warning: cell "' + S + r'contact_(\d+)" placed on top of itself\.\s+Ignoring the extra one\.$')
RX_LAY = re.compile(r'^Error while reading cell "' + B + r'(\w+)" \(byte position \d+\): Unknown layer/datatype in boundary, layer=(\d+) type=(\d+)$')
RX_LIM = re.compile(r'^Error limit set:\s+Remaining errors will not be reported\.$')

def kind(s):
    m = RX_DUP.match(s)
    if m and (m.group(1), int(m.group(2))) in DUP:
        return 'duplicate contact'
    m = RX_LAY.match(s)
    if m and (m.group(1), f'{m.group(2)}/{m.group(3)}') in LAY:
        return 'unmapped mask layer'
    if RX_LIM.match(s):
        return 'error limit notice'
    return None

def main():
    bad, missing = 0, int(len(sys.argv) < 2)
    for run in sys.argv[1:]:
        logs = sorted(glob.glob(os.path.join(run, '*magic*', '*.log')))
        if not logs:
            print(f'no Magic log in {run}')
            missing += 1
        for log in logs:
            counts = {'duplicate contact': 0, 'unmapped mask layer': 0, 'error limit notice': 0}
            other = []
            for line in open(log, errors='replace'):
                s = line.strip()
                if not (s.startswith('Error') or 'Calma output error' in s):
                    continue
                k = kind(s)
                if k:
                    counts[k] += 1
                else:
                    other.append(s)
            print(f'{os.path.relpath(log, run)}: allowed {counts}; not allowed {len(other)}')
            for o in other[:5]:
                print('   ', o[:150])
            bad += len(other)
    print('not-allowed Magic error lines:', bad)
    sys.exit(1 if bad or missing else 0)

if __name__ == '__main__':
    main()
