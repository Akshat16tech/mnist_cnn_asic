# make pv on the layout of record

make pv passes on p119_final_t1550_s2b in 21 minutes, run at commit 0c03919.

| Target | Result |
|---|---|
| pv-hash | the GDS is 1fcb24d6a591cd39 |
| pv-metrics | the 6 DRC, antenna and LVS counts of the flow run are 0 |
| pv-klayout | 0 items, SRAM areas left out of some rules |
| pv-magic | 0 errors, SRAMs read as abstracts |

LVS and antenna are read from the metrics of the flow run and did not run again. The planted faults for this target are in make_pv_faults_2026-12-28.

Files: make_pv.log, inputs.sha256 (GDS and rule deck), klayout_drc.xml.
