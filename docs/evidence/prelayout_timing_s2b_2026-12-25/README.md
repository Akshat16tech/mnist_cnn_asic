# Setup before placement, with and without the reset net, s2b

Step 12 of the flow run p119_final_t1550 reports -22.6414 ns of setup at nom_ss_100C_1v60 on the synthesis netlist. This check repeats that value and then holds rst_synced (_29162_/Q) at 0, to see what is left without the reset net. OpenSTA 2.6.0, synthesis netlist a0bf2e0802fbd65d, syn/constraints_pnr_t1550.sdc and the two libraries of step 12 (inputs.sha256). The clocks are ideal and there are no wires. No high-fanout net has been buffered yet.

| Case | Worst setup, ns | Path |
|---|---|---|
| As in step 12 | -22.6414 | starts at the reset flop _29162_ |
| rst_synced held at 0 | -6.4627 | _29439_ to _29723_ |
| rst_synced held at 0, only the worst signoff path | +3.7965 | _29279_ to _29726_ |

The -6.4627 ns is also a fanout problem: _29439_ drives 305 pins and 1.0334 pF, and its output alone takes 6.6629 ns.

At signoff, with wires, the real clock tree and the signoff constraints, the layout of record has positive setup slack at both register endpoints:

- _29279_ to _29726_, the same path: +1.1435 ns at nom_ss_100C_1v60 (period_sweep_s2b_2026-11-19/groups.txt).
- _29723_: +1.1464 ns at nom_ss_100C_1v60 and +0.7564 ns at max_ss_100C_1v60. The worst path into it now starts at _29279_, so the path from _29439_ has at least that much slack. Source: p119_final_t1550_s2b/11-openroad-stapostpnr, nom_ss_100C_1v60/max.rpt:440 and max_ss_100C_1v60/max.rpt:358 (not in git), and path_groups_s2b_2026-11-18/max_ss_100C_1v60.log:6.

The repair after placement therefore removed the -6.4627 ns. The three rows above are not signoff results.

At the cold corner ss_n40C_1v60, which is outside the 9 signoff corners, _29723_ is the worst setup endpoint: the path from _29279_ has -1.0869 ns at 15.5 ns. Setup at that corner closes at 16.6 ns (16.5869 ns), and operation at -40 C and 1.60 V is not claimed (DECISIONS.md DEC-21). Source: period_sweep_s2b_2026-11-19/cold/worst5.log:75 and corner_set_s2b_2026-11-20/README.md.
