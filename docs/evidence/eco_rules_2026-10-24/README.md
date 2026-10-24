# How the 19 ns ECO lists were made (recovered 2026-10-24)

scripts/eco/eco_19ns/swaps.txt and list.tsv, the inputs of the p63_19ns_eco post-route ECO, were built in scratch
folders that were deleted on 2026-10-22. The queries were saved there, but the step that turned their output into the
two lists was not. The folders came back from the scratch backup of 2026-10-22 (D:\mnist_cnn_backup\scratch_2026-10-22.tar.gz)
and both rules below were checked against the committed lists. They are what a generator for the next ECO has to do.

| List | Rule | Check |
|---|---|---|
| swaps.txt | buf_12 on the driver of every SRAM addr0/addr1 pin whose max_ss slew on p51_19ns, before the ECO, is above 0.077 ns | check/swap_rule.txt: 217 pins above, 217 drivers, equal to swaps.txt. The 3 pins under the cut are weight-buffer address pins at 0.0741 to 0.0769 ns |
| list.tsv | the address pins whose strike-1 worst slew over 9 corners (eco_19ns_2026-10-08/sram_addr_slew_strike1.tsv) is above 0.070 ns, in src/pins.tsv order, slew to 4 decimals; then the clk1 rows that appear in src/fail.tsv | check/list_rule.txt: 93 address rows and 1 clk1 row, byte-identical to list.tsv |

## Files

- src/drv.tcl: from scratch/s1399, the driver dump on the p51_19ns final ODB.
- src/q.tcl, src/pins.tsv, src/fail.tsv: from scratch/s1410. The masters in pins.tsv are already buf_12, so it was written
  on the strike-1 database, after the swaps. fail.tsv is the strike-1 violator list the clk1 row comes from.
- check/p51_swaprule.sh: extracts p51_19ns/final/odb and final/spef/max from D:\mnist_cnn_backup\p51_19ns_RUNDIR_2026-10-22.tar
  and runs report_check_types -max_slew at max_ss (check/slew.tcl, check/slew.log) with the two libraries on lines 1 and 2 of
  docs/evidence/signoff_run10_eco_2026-09-30/sta_standalone/so_ef854d9_eco_max.tcl and syn/constraints.sdc at 3e47315.
  That SDC has the AXI input delays of a4311f2, not p51's; arrival times do not enter the slew calculation.
- check/p51_addr_slew_max_ss.tsv: the 220 address pin slews from that run.
- check/swap_rule.py, check/list_rule.py: the two rules; their output is in swap_rule.txt and list_rule.txt.

## Limits

- The rules reproduce the lists. Why the cuts are 0.077 and 0.070 ns is in DEBUG_JOURNAL D-060 and in the
  eco_19ns_2026-10-08 README (strike 2 mistake).
- insert.tcl stops unless it inserts exactly ECO_NADDR address buffers and one clk1 buffer, and reproduce_19ns.sh expects
  217 swaps. Both are fixed to p51 and have to become parameters before the ECO runs on another layout.
