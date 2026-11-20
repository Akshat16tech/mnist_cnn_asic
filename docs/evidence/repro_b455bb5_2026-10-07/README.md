# Adopted floorplan rebuilt from a fresh clone (2026-10-07)

Question: does a fresh clone of b455bb5, run in the same environment, reproduce the adopted floorplan trial p4trial_r2, and does the adopted floorplan pass the layout signoff checks with the pinned Magic 8.3.489

Answer: partial: the adopted floorplan rebuilt from a fresh clone of b455bb5 on the same laptop matches every target (din, setup, address slew, DRC/LVS/XOR 0); not shown on a clean machine; environment outside the repo (Magic 8.3.489 in ~/tools, antlr4 PYTHONPATH fix, rc_calibration.env, PDK path) listed with sha256 in chain/deps.txt; no CI.

Run repro1 matched p4trial_r2 on din distinct-net length (33,093 um), max_ss setup at step 56 (+2.263 ns) and all 220 SRAM address-pin slews at max_ss, identical pin by pin (median 0.1362 ns, worst 0.4297 ns, 219 above 0.077). With Magic 8.3.489: KLayout DRC 0, hybrid Magic DRC 0, LVS 0, XOR 0, routing DRC 0, illegal overlap 0, and no Magic reader message outside the allowlist. Detailed routing is not bit-exact: 16 of 270 step 56 metrics differ, all router or power figures, by at most 0.03 % (wirelength 1,387,268 um against 1,387,272 um).

## Not clean yet

From checks/final_metrics.json and checks/slew_pin_compare.txt (max_ss_100C_1v60):

| check | repro1 |
|---|---|
| antenna | 33 nets, 42 pins |
| max slew, SRAM pins | 222 |
| max slew, standard-cell pins | 6 pins on 2 nets: _33755_/Y 0.811 ns and _28639_/Y 0.803 ns against 0.75 |
| max fanout | 1: wire1402/X, 17 against 16 |

Not measured on this floorplan: hold at the 9 corners, IR drop and EM, metal density, SDF gate-level simulation. These are closed once on the netlist of the new RTL, not on this one.

## Why p4trial_r2's own signoff is not used

p4trial_r2 started at 11:05 on 2026-10-06 with Magic 8.3 revision 621, before the Magic pin (f367f58, 15:37 the same day). Its XOR found 15,035,709 differences, its KLayout DRC log stops without a total and LVS never ran. repro1 uses the same resolved configuration (331 keys, 0 differing) with Magic 8.3.489 and gives XOR 0: confirmed by repro1 (root cause D-062, f367f58), not a new finding.

## Faults in the chain, corrected here

1. The slew row of chain/summary.txt compared the step 56 checks.rpt values (stage_table.txt line 31 of sram_addr_slew_repair_lib_2026-10-06) with the two-decimal values of compare/slew.tcl, so it printed FAIL (0.1400 / 0.4300). checks/slew_pin_compare.txt measures both runs from the same step 56 report: identical.
2. chain/step56.txt counts 16 differing metrics and lists 15. checks/step56_metrics_diff.txt lists all 16 from the two state_out.json files; the 16th is route__wirelength__iter:9.
3. The pass condition "DRC, LVS and XOR clean as in p4trial_r2" had no source, since p4trial_r2 has no such result.

## Files

- chain/: the reproduction chain (chain.sh), its log, status, summary, dependency list with sha256 (deps.txt), resolved.json comparison and step 56 comparison
- checks/: final metrics, final/ listing, signoff checker lines from flow.log, step 56 metric diff, address-pin slew comparison and violators by class, Magic reader message check (scripts/magic_log_check.py)
- hybrid_drc/: hybrid Magic DRC report (COUNT 0), script output with the tap-cell control line, /usr/bin/time output (11:14 wall clock, 715,240 kB peak)
- scripts/: the launcher (fresh clone, guard, chain), the trace script and the hybrid DRC runner

## Method

A fresh clone of b455bb5 was run with the p4trial_r2 environment (rc_calibration.env, the antlr4 4.13.2 fix for ioplace_parser, nice 10) through scripts/run_flow.sh, which applies the Magic pin. The hybrid Magic DRC ran from master at 73f5020, where scripts/magic_drc_hybrid.sh sources the pin, on repro1's final DEF.
