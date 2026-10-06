# SRAM address-pin slew: loads, drivers and the 0.077 ns target (2026-10-06)

The vendor SRAM Liberty limits max_transition to 0.04 ns on addr0, addr1 and wmask0 (default 0.5 ns elsewhere); 0.04 ns is the last index of its timing tables. Signoff STA reports these pins as max-slew violations at every corner; the flow counted them too (flow_settings.txt) and the waiver LIM-15 / W-SLEW covers them.

## What was measured

- Liberty (lib_summary.txt): max_transition per bus/pin: addr0 0.04, addr1 0.04, clk0 0.5, clk1 0.5, csb0 0.5, csb1 0.5, din0 0.5, dout0 0.5, dout1 0.5, web0 0.5, wmask0 0.04; timing tables 44, flat 36; setup/hold constraint tables flat on every input: True; values ['hold_rising -0.056', 'setup_rising 0.103'].
- Violators (violators_per_macro.txt, from docs/evidence/sram_corner_est_sta_2026-10-06): max_ss_100C_1v60: 220 violators on 11 macros, shapes {(('addr0', 10), ('addr1', 10)): 11}, slew 0.07..0.34 ns | max_ff_n40C_1v95: 206 violators on 11 macros, shapes {(('addr0', 10), ('addr1', 9)): 2, (('addr0', 10), ('addr1', 10)): 6, (('addr0', 10), ('addr1', 8)): 1, (('addr0', 10), ('addr1', 5)): 1, (('addr0', 8), ('addr1', 7)): 1}, slew 0.04..0.16 ns.
- Loads and drivers (nets2.tcl run from the repo; nets2.log; split.csv): max_ss: 216 of 220 above the target; max_ff: 32 of 206 above; wire fraction min 0.25 median 0.34 max 0.85; driver-to-pin distance min 23 median 28 max 439.
- Drivers above the target (split_summary.txt): driver prefix counts above target: {'load_slew': 110, 'wire': 99, 'max_cap': 4, 'max_length': 3}; 216 of 216 are the resizer's repair buffers (load_slew, wire, max_cap, max_length).

## Decision

- Target 0.077 ns at max_ss = 0.04 ns x 1.93 (the SS/TT delay factor used for the SRAM estimate libraries in docs/evidence/sram_corner_est_sta_2026-10-06).
- Exit for the final re-signoff: DRV 0 except SRAM addr0/addr1 max_transition rows, each at or below 0.077 ns at max_ss after the floorplan loop, each listed with its slew.
- Meeting 0.04 ns itself was rejected (best_transition.txt): median address-net load 0.01047 pF: best clkinv_16 0.0276 ns, lpflow_clkinvkapwr_16 0.0283 ns; max address-net load 0.09291 pF: best clkinv_16 0.1109 ns, lpflow_clkinvkapwr_16 0.1120 ns; the wire adds to these, and the timing tables are flat, so it changes no slack.
- Wire does not dominate (median wire fraction 0.34), so the fix is driver sizing, not driver placement.

## Not resolved

- Why repair_design left small buffers is not proven. Hypothesis: with DESIGN_REPAIR_MAX_SLEW_PCT 20 the repair target is 0.04 x 0.80 = 0.032 ns, which no buffer reaches at these loads; the logs of the producing run were not identified (the signoff run starts after placement). To be checked in the next flow run's repair_design log.
- STA is unaffected (all addr setup/hold tables flat); macro behaviour above 0.04 ns is unmeasured (LIM-01; transistor-level simulation not affordable, docs/evidence/sram_trim_read_2026-10-05).

Files: lib_summary.txt, violators_per_macro.txt, split_summary.txt, flow_settings.txt, best_transition.txt, split.csv, drivers_above_target.txt, nets2.tcl, nets2.log, libtree.py. MANIFEST.sha256 covers every file.
