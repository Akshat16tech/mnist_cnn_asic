# ir_em_eco2_2026-09-30

## Evidence ledger (forensics/evidence_ledger.csv)

- date: 2026-09-30; item: IR drop and EM on so_ef854d9_eco2: worst 0.773 mV edge-fed (0.86% of 90 mV); wire EM 2.57%; via EM at most 15.85% at one cut; evidence_path: docs/evidence/ir_em_eco2_2026-09-30/ir_em_summary.txt; evidence_commit: 4b25f97; sha256: 33058bc5cd8dac19b900f88658bcb1cb01397a65afeba7b0c86b63e43fd157dc; implementation_commits: 4b25f97; cites_runs: so_ef854d9_eco2

## Where the docs cite it

- docs/DEBUG_JOURNAL.md line 2027: Symptom: D-040. The flow's IR figure (0.162 mV at nom_tt on the signoff database) assumes a voltage source on every top strap. Re-measured with PDNSim on the signoff database at the ff_n40C_1v95 corner, 1.95 V, under two
- docs/WAIVERS.md line 16: | W-IR | Flow IR drop used the tool default voltage-source model (VSRC_LOC_FILES unset); re-measured with stated source models | MAJOR | Real IR drop higher than reported; timing at reduced local supply | so_ef854d9_eco2

## Files

- README.txt (3594 bytes)
- err_edge_VDD.rpt (0 bytes)
- err_edge_VSS.rpt (0 bytes)
- err_straps_VDD.rpt (0 bytes)
- err_straps_VSS.rpt (0 bytes)
- full_files_sha256.txt (820 bytes)
- ir_edge.log.txt (1952 bytes)
- ir_edge.tcl (801 bytes)
- ir_em_summary.txt (4414 bytes)
- ir_map_edge_VDD.png (121036 bytes, sha256 first 16 762d35ecd10bb7bf)
- ir_map_edge_VSS.png (121905 bytes, sha256 first 16 1996fd62db9f6c3a)
- ir_map_straps_VDD.png (100419 bytes, sha256 first 16 46920f3fbfcd5e5b)
- ir_map_straps_VSS.png (100947 bytes, sha256 first 16 9a8e2758d6ec1ef9)
- ir_straps.log.txt (1756 bytes)
- ir_straps.tcl (803 bytes)
- power_max_ff.log.txt (561 bytes)
- power_max_ff.rpt (840 bytes)
- power_max_ff.tcl (1178 bytes)
- power_sram_max_ff.rpt (1051 bytes)
- run_ir.sh (335 bytes)
- times.txt (90 bytes)
- vsrc_edge_VDD.loc (3022 bytes)
- vsrc_edge_VSS.loc (3022 bytes)
- watch.sh (412 bytes)
- worst200_em_edge_VDD.csv (11733 bytes)
- worst200_em_edge_VSS.csv (11777 bytes)
- worst200_em_straps_VDD.csv (11885 bytes)
- worst200_em_straps_VSS.csv (11883 bytes)
- worst200_v_edge_VDD.csv (10855 bytes)
- worst200_v_edge_VSS.csv (10836 bytes)
- worst200_v_straps_VDD.csv (11268 bytes)
- worst200_v_straps_VSS.csv (11319 bytes)
