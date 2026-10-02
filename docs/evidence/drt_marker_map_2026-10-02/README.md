# Where detailed routing starts: DRC marker maps after iterations 0 and 1 (2026-10-02)

Question: the signoff run so_ef854d9 converged in detailed routing from 16,259 violations after
iteration 0 to 0 after iteration 5 (16,259, 7,594, 6,729, 506, 12, 0). Where are the violations
when the router starts, and are they at the SRAM macros or in the logic?

Method: OpenLane's own OpenROAD.DetailedRouting step rerun alone from the signoff run's saved
input state (45-openroad-detailedrouting/state_in.json) through scripts/run_flow.sh, with one
override: DRT_OPT_ITERS=0 (iteration 0 only; run drt_iter0only_so_ef854d9_2026-10-02) and
DRT_OPT_ITERS=1 (iterations 0 and 1; run drt_iter0_so_ef854d9_2026-10-02). Same config, RTL and
SDC as ef854d9 (0 changed files), same PDK version (resolved PDK_ROOT identical). Each run's
marker file was parsed (drc_map.py) into a table by violation type and layer, a 50 um heat map
with the 11 SRAM outlines, and the share of shorts within 20 um of an SRAM outline. The parser's
count must equal the router's own count, and both counts must equal the signoff run's.

Result:
- Reproduced exactly: iteration 0 gives 16,259 violations and iteration 1 gives 7,594, the
  signoff run's numbers, so these maps are the signoff design's.
- After iteration 0 (16,259): met1 12,680 (78.0 %), shorts 10,172 (62.6 %);
  shorts within 20 um of an SRAM outline: 0. The densest short bins lie in
  x 1,000 to 1,500 um, y 750 to 1,450 um, peak 194 shorts in one 50 um bin.
- After iteration 1 (7,594): met1 6,570 (86.5 %), shorts 5,913 (77.9 %);
  shorts within 20 um of an SRAM outline: 0. Densest bins in x 950 to 1,500 um, y 950 to 1,300 um, peak
  122.

Reading: the router's starting violations are met1 shorts in the standard-cell logic in the
middle of the die, between the macro ring, not at the SRAM pins. That is the region the
address-generation and controller rework shrinks.

Files: iter0_markers.png, iter0_table.txt, iter1_markers.png, iter1_table.txt, drc_map.py,
iter0_markers.drc.gz, iter1_markers.drc.gz (the routers' marker files), iter0_drt.log.txt,
iter1_drt.log.txt (iteration lines of each run's log), drt0b.sh, drt0c.sh (the launch scripts),
MANIFEST.sha256.
