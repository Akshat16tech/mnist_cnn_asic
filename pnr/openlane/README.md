# pnr/openlane

config.json is the signoff configuration: 19 ns clock, die 2200 x 2200 um. It produced the signoff database p63_19ns_eco (the p51_19ns flow run plus the post-route ECO in docs/evidence/eco_19ns_2026-10-08). scripts/run_flow.sh reads it. The floorplan it sets up is described in docs/FLOORPLAN.md.

pin_order_p4trial.cfg is the pin file config.json names in FP_PIN_ORDER_CFG. It puts every pin on the west edge.

The 30 ns floorplan configuration config_w11_die2200_fn.json, and the scripts that read it, were removed in e7fcb3d; they are in tag signoff-19ns-2026-10-15. The other die-size, floorplan and resizer trial configurations are in archive/pnr_configs/, one line each in docs/history/archive/README.md.
