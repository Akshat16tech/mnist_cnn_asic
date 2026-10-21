# archive

Flow configs from experiments that finished, kept so the runs in forensics/ledger.csv
and the evidence folders that name them can be traced to the exact settings. None of
them is the signoff config, which is pnr/openlane/config.json at tag
signoff-19ns-2026-10-15.

| Path | What it is |
|---|---|
| experiments/floorplan_sweep/ | The first floorplan sweep point, fpsweep_1, with and without the congestion allowance (DECISIONS.md LIM-04, DEC-12) |
| pnr_configs/config_die2800.json | A 2,800 um die point |
| pnr_configs/config_w11_*.json | Die-size (2,100 to 2,800 um) and arrangement variants of the 11-macro design: ring or grid placement, weight banks at N or FN (DECISIONS.md LIM-13) |
