# sram_liberty_tables_2026-10-01

This folder had no README. The lines below are what the repo already records about it.

## Evidence ledger (forensics/evidence_ledger.csv)

- date: 2026-10-01; item: SRAM Liberty (8x1024_8 TT open_pdks 0fe599b2) setup 0.103 ns and hold -0.056 ns are constant at every slew point; clock-to-dout varies only with load; max_transition 0.04 ns only on addr0 addr1 wmask0; LIM-15 bound: setup fails only above a 16.405 ns requirement and hold has 0.186 ns margin at min_ff; evidence_path: docs/evidence/sram_liberty_tables_2026-10-01/tables_8x1024_8_TT.txt; evidence_commit: 1ab6795; sha256: a0d972fb9e37ffd50fb07ab45bbb10a7b35f23067c7f7bdfd35caa498088756f; implementation_commits: 1ab6795; cites_runs: so_ef854d9_eco2

## Where the docs cite it

- docs/WAIVERS.md line 14: | LIM-15 / W-SLEW | SRAM addr0/addr1 input slew exceeds the SRAM Liberty max_transition 0.04 ns on all 220 address pins; the SRAM tables stop at 0.04 ns and are flat across slew (setup 0.103 ns, hold -0.056 ns at every p

## Files

- README.txt (1008 bytes)
- dump_lib_tables.py (1632 bytes)
- tables_8x1024_8_TT.txt (1250 bytes)
