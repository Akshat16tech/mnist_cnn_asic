# pnr/openlane

config_final_t1550.json is the configuration of record: 15.5 ns clock, die 2084.08 x 2058.56 um. It built p119_final_t1550, and the post-route ECO on that run gives the layout of record, p119_final_t1550_s2b. It uses pin_order_ring_n.cfg, which puts every pin on the north edge, and custom_pdn_cfg.tcl. The settings are listed in docs/IMPLEMENTATION.md and the floorplan is in docs/FLOORPLAN.md.

config.json is the earlier 19 ns layout: die 2200 x 2200 um, p63_19ns_eco (the p51_19ns flow run plus the post-route ECO in docs/evidence/eco_19ns_2026-10-08). Its pin file, pin_order_p4trial.cfg, puts every pin on the west edge, and its floorplan is in docs/history/FLOORPLAN_19ns.md.

scripts/run_flow.sh reads config.json unless RUN_FLOW_CONFIG names another file, so set it to config_final_t1550.json to build the record (docs/REPRODUCE.md).

The 30 ns floorplan configuration config_w11_die2200_fn.json, and the scripts that read it, were removed in e7fcb3d; they are in tag signoff-19ns-2026-10-15. The other die-size, floorplan and resizer trial configurations are in docs/history/archive/pnr_configs/, one line each in docs/history/archive/README.md.
