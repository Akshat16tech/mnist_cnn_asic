# macro_halfcycle_2p6_2026-10-07

This folder had no README. The lines below are what the repo already records about it.

## Evidence ledger (forensics/evidence_ledger.csv)

- date: 2026-10-07; item: macro nets and half-cycle read on the 2.6 database: din 32874 um (33.7 % below signoff); setup from SRAM max_ss +9.164; hold into SRAM min_ff +0.124; half-cycle floor 11.672 ns at max_ss (was 16.264); controls equal the flow; evidence_path: docs/evidence/macro_halfcycle_2p6_2026-10-07/MANIFEST.sha256; evidence_commit: 3e4915a; sha256: f1a0e396f5f9d6d6bed2ef07e6e23255bdc017e495057fc3faa16ef89dcc1590; implementation_commits: e1999ca; cites_runs: checkpoint_2p6_2026-10-07

## Where the docs cite it

- docs/DECISIONS.md line 711: Half-cycle read (2026-10-06, D-065): on the adopted floorplan the SRAM read keeps +0.955 ns at a 19 ns period with the SS estimate (floor 17.09 ns) and +1.368 ns with TT data (floor 16.264 ns) at max_ss_100C_1v60; no del

## Files

- MANIFEST.sha256 (2445 bytes)
- summary.txt (1447 bytes)
- summary_run.txt (3378 bytes)
- half/body.tcl (1302 bytes)
- half/max_ff_n40C_1v95.log.txt (81510 bytes)
- half/max_ff_n40C_1v95.tcl (689 bytes)
- half/max_ss_100C_1v60.log.txt (81445 bytes)
- half/max_ss_100C_1v60.tcl (689 bytes)
- half/max_tt_025C_1v80.log.txt (81509 bytes)
- half/max_tt_025C_1v80.tcl (689 bytes)
- half/min_ff_n40C_1v95.log.txt (81512 bytes)
- half/min_ff_n40C_1v95.tcl (689 bytes)
- half/min_ss_100C_1v60.log.txt (81383 bytes)
- half/min_ss_100C_1v60.tcl (689 bytes)
- half/min_tt_025C_1v80.log.txt (81507 bytes)
- half/min_tt_025C_1v80.tcl (689 bytes)
- half/nom_ff_n40C_1v95.log.txt (81511 bytes)
- half/nom_ff_n40C_1v95.tcl (689 bytes)
- half/nom_ss_100C_1v60.log.txt (81445 bytes)
- half/nom_ss_100C_1v60.tcl (689 bytes)
- half/nom_tt_025C_1v80.log.txt (81507 bytes)
- half/nom_tt_025C_1v80.tcl (689 bytes)
- macro/body.tcl (2036 bytes)
- macro/max_ss_100C_1v60.log.txt (37390 bytes)
- macro/max_ss_100C_1v60.tcl (724 bytes)
- macro/min_ff_n40C_1v95.log.txt (37395 bytes)
- macro/min_ff_n40C_1v95.tcl (724 bytes)
