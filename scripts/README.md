# scripts

| Group | Files |
|---|---|
| Run the flow | run_flow.sh (one OpenLane run; loads the calibrated RC; refuses to reuse a run folder), run_flow_checked.sh (the same after env_check.sh passes), magic_pin.sh (Magic 8.3.489 pin), ../env/yosys_docker_wrapper.sh (synthesis in the pinned image), reproduce_19ns.sh (the whole signoff database from a tag; docs/REPRODUCE.md) |
| Post-route ECO | eco/antenna_post_route.*, eco/post_route_insert.*, eco/eco_19ns/ (the 19 ns inputs; docs/IMPLEMENTATION.md) |
| Signoff checks | signoff/pack_a (database, DRC and STA checks), signoff/pack_b (timing tables, minimum period), signoff/pack_c (IR drop, EM, density), signoff/magic_drc_hybrid.sh with signoff/drc_hybrid.tcl, signoff/canary/plant_m2_spacing.tcl (planted met2 spacing fault), checks/magic_log_check.py, sta/body_19ns.tcl, sta/sta_io_report.* |
| Equivalence | signoff/run_eqy.sh, ../env/install_formal_tools.sh |
| Floorplan and routing analysis | report/congestion_split.py, report/congestion_bands.py, report/fp_pin_map.py, report/parse_spef.py |
| Records | signoff/collect_counts.sh (counts of record and view hashes of one run, make counts), checks/lvs_record_check.sh (hashes of the 14 files behind the LVS result), checks/verify_headline.sh (the command block of docs/VERIFY.md, exit 1 on a FAIL), report/ppa_table.sh (area, timing and power of one run, make ppa), checks/check_cell_exclusions.sh (cells of a netlist that are on an exclusion list of the PDK), report/qor_table.py (analysis/qor/qor.csv from the ledger), flow/gen_signoff.py, flow/gen_sdc.py (one-off SDC comment rewrite of 2026-10-08), checks/gds_fingerprint.py, checks/gds_strnames.py |
| Figures S12 to S81 | report/fig_*.py with report/figlib.py, and report/deflib.py for the layout figures; each takes the repo and an output folder (docs/figures/FIGURES.md) |
| Checks on the repo | ci/check_synth.py (CI pass criteria), checks/check_manifests.sh (every MANIFEST.sha256 in docs/evidence), checks/gate_tests.sh (one wrong and one clean input per gate), checks/sram_gate_canary.tcl (antenna check with and without the SRAM gate areas), checks/check_release_inputs.sh (signoff inputs against the release hashes), checks/check_readme_sources.py (every README number found in the file it cites), checks/check_sources.sh, checks/flow_guard.py, checks/known_benign.txt |
| Long runs on the laptop | run/ (guarded launcher, power watcher, keep-awake; run/README.md). GUARD_MAX_MB of the launcher limits file size and not memory; the memory of one z3 run is in docs/evidence/z3_memory_2026-09-23 |

## Strict mode

The live shell scripts under scripts/ and tb/ are shellcheck clean (0.11.0) and run with set -u, except margin_scan.sh, which has not been checked for unset names. set -e is not used where a failing command is expected: env_check.sh and the two guard scripts in run/ collect failures and report them, and reproduce_19ns.sh assigns counts with grep -c, which exits 1 on a count of 0. magic_pin.sh is sourced, so it sets no shell options. ../env/install_formal_tools.sh runs with set -euo pipefail. Scripts under docs/evidence are kept as they ran.

## Fixed paths and older names

The hashes of these scripts are in eco/p119_t1550/MANIFEST.tsv or eco/renames.tsv, so they stay as they ran. eco/margin_scan.sh has the repo and the PDK at the paths of one machine. eco/mk_pass4.py calls itself mk_pass4_v1.py in its usage text. eco/antenna_post_route.tcl names docs/DEBUG_JOURNAL.md, which is docs/journal/DEBUG_JOURNAL.md, and slew_buffers_v3.tcl, which is slew_buffers.tcl. eco/clkpins.py calls itself clkpins_v1.py. eco/p119_t1550/replay_s2b.sh takes the PDK folder as the argument LIBS_REF.

signoff/pack_a/run.sh, signoff/pack_b/run.sh and signoff/pack_b/tables_b.py read syn/constraints.sdc, the 19 ns SDC. On the 15.5 ns layout they would report slack at the wrong period.
