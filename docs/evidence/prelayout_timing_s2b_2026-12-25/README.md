# Setup before placement, with and without the reset net, s2b

Step 12 of the flow run p119_final_t1550 reports -22.6414 ns of setup at nom_ss_100C_1v60 on the synthesis netlist. This check repeats that value and then holds rst_synced (_29162_/Q) at 0, to see what is left without the reset net. OpenSTA 2.6.0, synthesis netlist a0bf2e0802fbd65d, syn/constraints_pnr_t1550.sdc and the two libraries of step 12 (inputs.sha256). The clocks are ideal and there are no wires. No high-fanout net has been buffered yet.

| Case | Worst setup, ns | Path |
|---|---|---|
| As in step 12 | -22.6414 | starts at the reset flop _29162_ |
| rst_synced held at 0 | -6.4627 | _29439_ to _29723_ |
| rst_synced held at 0, only the worst signoff path | +3.7965 | _29279_ to _29726_ |

The -6.4627 ns is also a fanout problem: _29439_ drives 305 pins and 1.0334 pF, and its output alone takes 6.6629 ns.

Only the last row can be set beside signoff. The same path has +1.1435 ns at nom_ss_100C_1v60 in the layout of record (period_sweep_s2b_2026-11-19/groups.txt), with wires, the real clock tree and the signoff constraints. The first two rows say nothing about the finished layout.
