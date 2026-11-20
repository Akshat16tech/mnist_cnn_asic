# checkpoint_2p6_2026-10-07

This folder had no README. The lines below are what the repo already records about it.

## Evidence ledger (forensics/evidence_ledger.csv)

- date: 2026-10-07; item: 2.6 checkpoint at 30 ns (Phase 2 RTL on the adopted floorplan): KLayout DRC LVS XOR route DRC 0; hybrid Magic DRC 0; setup and hold met at 9 corners (worst max_ss +9.164 / min_ff +0.124 ns); antenna 43 nets pre-ECO; slew 223 all on SRAM pins; evidence_path: docs/evidence/checkpoint_2p6_2026-10-07/MANIFEST.sha256; evidence_commit: 9bfef90; sha256: f9625677129ba6fcd7ae5fa51c900c9c0467134efaaaf977226fc9781e2bdd7a; implementation_commits: e1999ca; cites_runs: repro_b455bb5_2026-10-07
- date: 2026-10-07; item: macro nets and half-cycle read on the 2.6 database: din 32874 um (33.7 % below signoff); setup from SRAM max_ss +9.164; hold into SRAM min_ff +0.124; half-cycle floor 11.672 ns at max_ss (was 16.264); controls equal the flow; evidence_path: docs/evidence/macro_halfcycle_2p6_2026-10-07/MANIFEST.sha256; evidence_commit: 3e4915a; sha256: f1a0e396f5f9d6d6bed2ef07e6e23255bdc017e495057fc3faa16ef89dcc1590; implementation_commits: e1999ca; cites_runs: checkpoint_2p6_2026-10-07

## Files

- MANIFEST.sha256 (1107 bytes)
- summary.txt (1105 bytes)
- magic_drc_hybrid/drc_violations.magic.rpt (107 bytes)
- magic_drc_hybrid/magic_log_excerpt.txt (595 bytes)
- magic_drc_hybrid/result.txt (117 bytes)
- signoff/flow_inputs.sha.txt (17 bytes)
- signoff/metrics.csv (14380 bytes)
- signoff/metrics.json (16441 bytes)
- signoff/p26.log.txt (3025 bytes)
- signoff/slew.txt (301 bytes)
- signoff/slew_pins.txt (8099 bytes)
- signoff/summary.txt (2058 bytes)
- signoff/time_flow.txt (776 bytes)
