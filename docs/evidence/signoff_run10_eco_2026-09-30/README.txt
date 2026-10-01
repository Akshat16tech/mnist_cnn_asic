Run 10 antenna and slew ECO to signoff, 2026-09-29 to 2026-09-30 (Steps 666 to 687)

Signoff database: pnr/openlane/runs/so_ef854d9_eco2 (run 10 so_ef854d9, ECO eco10e_margin_2026-09-30, signoff chain from its state_eco.json). so_ef854d9_eco is kept as the fallback.

Result on so_ef854d9_eco2 (eco2_read.txt, eco2_metrics.json, magic_drc_hybrid_eco2.rpt):
1. Route DRC 0, KLayout DRC 0, LVS 0, XOR 0, hybrid Magic DRC COUNT 0 with the tap cell read from the full mag view.
2. Antenna 0 nets and 0 pins (run 10 had 41 nets and 50 pins).
3. Setup and hold met at all 9 corners with full OCV derate: worst setup +1.446 ns (max_ss), worst hold +0.089 ns (max_ff), TNS 0.
4. Max slew: 0 standard-cell pins at all 9 corners. The 220 remaining rows are SRAM input pins against the vendor 0.04 ns table edge (LIM-15). Max cap 0, max fanout 0.
5. Disconnected pins 88, critical 0, same as every earlier run.
6. Instances 58,624 (+102 against run 10, equal to the 102 added diodes, 445 to 547 in the netlist). Wire length 1,430,219 um from the ECO route log (+38,349 um, +2.76 % against run 10's 1,391,870). Power 22.813 mW against 22.768 mW.

How it got there:
1. First ECO (eco1_antenna_eco.log.txt, chain so_ef854d9_eco, eco1_chain_metrics_extract.txt): 3 slow-corner slew drivers upsized to x2 plus the antenna repair. Antenna 41 to 1 to 0, 546 diodes, all signoff checks clean, but the full re-route moved one other a2111oi_1 driver (_21821_) to 0.783 ns against 0.75 ns at max_ss, and setup fell from +1.671 to +1.453 ns on the same worst path.
2. Margin analysis (sta_standalone/): standalone OpenSTA on both final databases at the 3 ss RC corners with the signoff SDC reproduced the flow exactly (setup 1.671 and 1.453, slew rows 230/230/230 and 222/220/220). Worst standard-cell driver slew increase between the two routes: 0.120 ns. A threshold of 0.75 minus twice that (0.51 ns) gave 73 drivers, 33 without an x2 cell, so the list was cut to drivers at or above 0.63 ns in either route plus the 4 named ones: 22 drivers, 17 to x2 and 5 x2 cells to x4, +142.64 um2 of cell area. Hold buffers were not touched.
3. Second ECO (eco2_margin_eco.log.txt, eco2_overnight_status.txt): 22 swaps, antenna 2 to 0 in two loops, 547 diodes, then the chain so_ef854d9_eco2. Setup +1.446 ns against +1.453 ns after the first ECO, hold +0.089 against +0.088.

ECO script notes (scripts/eco, ac0d10c): in OpenROAD ad808fd, swapMaster crashes unless Liberty is read before read_db, and it crashes in the incremental global-route callback, so the script legalizes the swapped cells and runs a full global route (14 s) before the full detailed route.

Metrics not to quote from the ECO chains: route__wirelength and antenna_diodes_count are carried over from run 10's state and ir__drop__worst is an ideal-source figure. Diodes come from the netlist and wire length from the ECO route log.

Not covered here: IR drop with real pad sources, electromigration, gate-level simulation of the final netlist, the corner behind power__total.

ECO script sha256 at ac0d10c, the only commit that touches scripts/eco (unchanged since):
8ae3b5a7a288666a2ef125dae66098f6ef4adc1789b2dd27285a9f22b6389dfa  scripts/eco/antenna_post_route.sh
9c589eec6b09e643e1f7c4c4a2cb4b87fef839d8f0b9aa84b4d34f316e4426ec  scripts/eco/antenna_post_route.tcl
