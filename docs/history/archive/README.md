# archive

Flow configs from experiments that finished, kept so the runs in analysis/ledgers/ledger.csv
and the evidence folders that name them can be traced to the exact settings. None of
them is a signoff config: the 19 ns signoff used pnr/openlane/config.json (tag
signoff-19ns-2026-10-15), and the 15.5 ns layout of record uses
pnr/openlane/config_final_t1550.json (tag signoff-15.5ns-2026-10-30).

| Path | What it is |
|---|---|
| experiments/floorplan_sweep/ | The first floorplan sweep point, fpsweep_1, with and without the congestion allowance (DECISIONS.md LIM-04, DEC-12) |
| pnr_configs/config_die2800.json | A 2,800 um die point |
| pnr_configs/config_w11_*.json | Die-size (2,100 to 2,800 um) and arrangement variants of the 11-macro design: ring or grid placement, weight banks at N or FN (DECISIONS.md LIM-13) |
| pnr_configs/config_die1650x2060.json, config_die1750x2060.json, config_die1900x2060.json | Die-width points of the grid floorplan at 19 ns: DIE_AREA 1,650, 1,750 and 1,900 by 2,060 um |
| pnr_configs/config_ring_c40_h1069_g015.json and the s2 to s5 files | Ring c40 with a 10.69 um vertical macro halo and GRT hold margin 0.15; s2 to s5 move macros by whole rows (PDN-0110 probes). config_final_t1550.json is s5 at 15.5 ns |
| pnr_configs/config_ring_c40_h10_cd50.json | Ring c40 h10 with CTS_SINK_CLUSTERING_MAX_DIAMETER 50 |
| pnr_configs/config_ring_c40_h10_ctsss.json | Ring c40 h10 with CTS_CORNERS set to max_ss_100C_1v60 only |
| pnr_configs/config_ring_c40_h10_g015.json, config_ring_c40_h10_grt010.json | Ring c40 h10 with GRT_RESIZER_HOLD_SLACK_MARGIN 0.15 and 0.10 |
| pnr_configs/config_ring_c40_h10_pl000.json, config_ring_c40_h10_pl005.json | Ring c40 h10 with PL_RESIZER_HOLD_SLACK_MARGIN 0.0 and 0.05 |
| pnr_configs/config_ring_c40_h10_t1525.json, _t1550.json, _t1575.json | Ring c40 h10 at 15.25, 15.5 and 15.75 ns with GRT hold margin 0.15 |
| sdc/constraints_t1525.sdc, constraints_pnr_t1525.sdc, constraints_t1575.sdc, constraints_pnr_t1575.sdc | Signoff and PnR SDCs of the 15.25 and 15.75 ns points |
