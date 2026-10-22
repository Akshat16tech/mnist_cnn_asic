# Evidence renames, 2026-09-24

Evidence files and folders were renamed to plain names. Their contents are unchanged, so references inside evidence files and in docs/history/ still use the old names. Old name, new name:

- p0_closeout.txt -> repo_cleanup_closeout.txt
- p0_ls_files.txt -> repo_cleanup_ls_files.txt
- p1_5_harness.txt -> input_quantizer_check.txt
- p1_6_reference.txt -> golden_model_reference.txt
- p18_2d81b63 -> synth_2d81b63
- p18_fsm_ab_2026-09-23.txt -> fsm_encoding_ab_2026-09-23.txt
- p19_eqy_2d81b63 -> eqy_2d81b63
- p19_gls_2d81b63 -> gls_2d81b63
- regression_500_p14_2026-09-23.log -> regression_500_2026-09-23.log
- regression_500_p14_2026-09-23_results.xml -> regression_500_2026-09-23_results.xml

# Doc renames, 2026-10-22

Evidence files and forensics/evidence_ledger.csv rows written before this date use the old names.

- docs/SDC_RATIONALE.md -> docs/CONSTRAINTS.md
- docs/SDC_HISTORY.md -> docs/history/SDC_HISTORY.md
- docs/HARNESS.md -> docs/VERIFICATION.md
- docs/FINDINGS.md -> docs/history/FINDINGS.md
- docs/FLOORPLAN_RATIONALE.md -> docs/FLOORPLAN.md
- docs/CLOSURE_DIARY.md -> docs/history/CLOSURE_DIARY.md
- docs/HOST_INTERFACE_AND_BRINGUP.md -> docs/ARCHITECTURE.md (host interface, bring-up and time per image sections)
- sim/top_results.json -> docs/history/sim_top_results_2026-08-11.json
