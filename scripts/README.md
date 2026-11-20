# scripts

| Group | Files |
|---|---|
| Run the flow | run_flow.sh (one OpenLane run; loads the calibrated RC; refuses to reuse a run folder), magic_pin.sh (Magic 8.3.489 pin), tools/yosys_docker_wrapper.sh (synthesis in the pinned image), reproduce_19ns.sh (the whole signoff database from a tag; docs/REPRODUCE.md) |
| Post-route ECO | eco/antenna_post_route.*, eco/post_route_insert.*, eco/eco_19ns/ (the 19 ns inputs; docs/IMPLEMENTATION.md) |
| Signoff checks | signoff/pack_a (database, DRC and STA checks), signoff/pack_b (timing tables, minimum period), signoff/pack_c (IR drop, EM, density), magic_drc_hybrid.sh with magic/drc_hybrid.tcl, magic_log_check.py, sta/body_19ns.tcl, sta_io_report.* |
| Equivalence | run_eqy.sh, install_formal_tools.sh |
| Floorplan and routing analysis | congestion_split.py, congestion_bands.py, fp_pin_map.py, parse_spef.py |
| Records | qor_table.py (docs/qor.csv from the ledger), gen_signoff.py, gen_sdc.py (one-off SDC comment rewrite of 2026-10-08), gds_fingerprint.py, gds_strnames.py |
| Checks on the repo | ci/check_synth.py (CI pass criteria), check_readme_sources.py (every README number found in the file it cites), check_sources.sh, flow_guard.py, known_benign.txt |
| Long runs on the laptop | run/ (guarded launcher, power watcher, keep-awake; run/README.md) |

## Strict mode

The live shell scripts under scripts/ and tb/ are shellcheck clean (0.11.0) and run with set -u, except margin_scan.sh, which has not been checked for unset names. set -e is not used where a failing command is expected: env_check.sh and the two guard scripts in run/ collect failures and report them, and reproduce_19ns.sh assigns counts with grep -c, which exits 1 on a count of 0. magic_pin.sh is sourced, so it sets no shell options. install_formal_tools.sh runs with set -euo pipefail. Scripts under docs/evidence are kept as they ran.
