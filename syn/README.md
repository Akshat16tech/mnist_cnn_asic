# syn

| File | Period | Read by |
|---|---|---|
| constraints_t1550.sdc | 15.5 ns | Signoff STA of the layout of record (SIGNOFF_SDC_FILE in pnr/openlane/config_final_t1550.json) |
| constraints_pnr_t1550.sdc | 15.5 ns | Placement, CTS, routing and repair of the layout of record (PNR_SDC_FILE) |
| constraints.sdc | 19 ns | Signoff STA of the earlier layout p63_19ns_eco (pnr/openlane/config.json) |
| constraints_pnr.sdc | 19 ns | Placement, CTS, routing and repair of the earlier layout |

The PnR file of each pair differs from its signoff file only in set_max_transition (0.6 ns
against 0.75 ns) and set_max_fanout (10 against 16). The two pairs differ only in the two clock
periods. Every line and its reason is in docs/CONSTRAINTS.md.
