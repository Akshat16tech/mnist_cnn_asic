# sram_sensitivity_eco2_2026-09-30

This folder had no README. The lines below are what the repo already records about it.

## Evidence ledger (forensics/evidence_ledger.csv)

- date: 2026-09-30; item: SRAM timing sensitivity on so_ef854d9_eco2 (TT-only SRAM Liberty): setup from SRAM fails only at 16.48x TT clk-to-dout (max_ss; 30 ns); hold from SRAM cannot fail (+14.650 ns at zero SRAM delay; min_ff); hold into SRAM fails only if its requirement grows 0.186 ns (min_ff); evidence_path: docs/evidence/sram_sensitivity_eco2_2026-09-30/bounds.txt; evidence_commit: 7c75922; sha256: 947a9ae84d7cd3745be60d18afe7def4acaca2a1cebb9755fd53f904d7fde9e0; implementation_commits: 7c75922; cites_runs: so_ef854d9_eco2

## Where the docs cite it

- docs/DECISIONS.md line 723: late and 0.95 early reproduce the flow slacks. Evidence: `docs/evidence/sram_sensitivity_eco2_2026-09-30`.
- docs/WAIVERS.md line 13: | LIM-01 | SRAM has only a TT Liberty; all 9 corners time the 11 macros with TT arcs | MAJOR | SRAM setup/hold at SS or FF differs from TT; a hold miss at FF into the SRAM | Worst hold into the 374 SRAM input pins: +0.18

## Files

- README.txt (2717 bytes)
- bounds.txt (2239 bytes)
- lib2.py (3789 bytes)
- lib2.txt (1897 bytes)
- max_ff_n40C_1v95_hold.log.txt (1156 bytes)
- max_ff_n40C_1v95_hold.tcl (2890 bytes)
- max_ss_100C_1v60_setup.log.txt (2635 bytes)
- max_ss_100C_1v60_setup.tcl (2891 bytes)
- min_ff_n40C_1v95_hold.log.txt (1148 bytes)
- min_ff_n40C_1v95_hold.tcl (2890 bytes)
- sram_lib_dump.py (2994 bytes)
- sram_tt_constraints.txt (4092 bytes)
- sweep_body.tcl (2250 bytes)
