# ECO list generator, checked on p51_19ns (2026-10-24)

scripts/eco/make_eco_lists.py builds the two post-route ECO inputs from a run's own reports, with the rules in
docs/evidence/eco_rules_2026-10-24. Run on p51_19ns before its ECO, it gives files byte-identical to the ones the
p63_19ns_eco run used (check.txt).

| Step | Input | Output | Result |
|---|---|---|---|
| slews | p51_19ns/56-openroad-stapostpnr/*/checks.rpt, 9 corners, from D:\mnist_cnn_backup\p51_19ns_RUNDIR_2026-10-22.tar | p51_slews.tsv | 220 address pins, 1 clk1 pin; worst corner max_ss for the address pins |
| swaps, cut 0.077 ns | p51_slews.tsv, eco_rules_2026-10-24/src/pins.tsv | swaps.txt | 217 drivers, equal to scripts/eco/eco_19ns/swaps.txt |
| list, band 0.070 ns | strike1_slews.tsv, the same pins.tsv | list.tsv | 93 address rows and 1 clk1 row, equal to eco_19ns_2026-10-08/list.tsv |

strike1_slews.tsv is eco_19ns_2026-10-08/sram_addr_slew_strike1.tsv plus the clk1 row of eco_rules_2026-10-24/src/fail.tsv,
because the strike-1 run directory was not kept. The flow's checks.rpt and the standalone STA of
eco_rules_2026-10-24/check (SS estimate SRAM library) give the same 220 slews at max_ss within 0.00005 ns, so the
generator reads checks.rpt and needs no STA of its own.

Other files added with this:

- scripts/eco/eco_pins.tcl: byte copy of the recovered query eco_rules_2026-10-24/src/q.tcl; writes pins.tsv for an ODB.
- scripts/eco/insert.tcl: scripts/eco/eco_19ns/insert.tcl with the clk1 check taken from ECO_NCLK instead of a fixed 1
  (insert_diff.txt). The eco_19ns copy stays as p63 ran it. make_eco_lists.py list prints the ECO_NADDR and ECO_NCLK a
  layout needs.
