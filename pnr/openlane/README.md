# pnr/openlane

config.json is the signoff configuration: 19 ns clock, die 2200 x 2200 um. It produced the signoff database p63_19ns_eco (the p51_19ns flow run plus the post-route ECO in docs/evidence/eco_19ns_2026-10-08). scripts/run_flow.sh reads it.

config_w11_die2200_fn.json is the 30 ns floorplan configuration that scripts/gate_p3.py, docs/RESULTS.md and docs/CLOSURE_DIARY.md refer to. It is not the signoff configuration.

The other die-size, floorplan and resizer trial configurations, all at 30 ns, are in archive/pnr_configs/.
