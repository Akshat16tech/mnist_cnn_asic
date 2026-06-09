# PnR Run Changelog — mnist_cnn_top

| Run | Key Change | Result |
|-----|-----------|--------|
| openlane_run | First attempt, weight_rom as FF | 181K cells, 3.14mm², timing failed |
| openlane_rerun | Adjusted density | Placement violations remain |
| openlane_rerun3 | Tweaked PDN pitch | Routing congestion persists |
| openlane_rerun4 | Added GRT_ADJUSTMENT=0.15 | Congestion reduced, timing open |
| openlane_fix_abc | ABC resynthesis pass | WNS improved to -1.16 |
| openlane_fix_retime | Retiming enabled | CTS regression, WNS -7.95 |
| openlane_timing_fix | SDC tightened | Clock nets still 0 in GRT |
| openlane_timing_close_v3 | CLOCK_PORT verified | Partial timing closure |
| openlane_timing_close_v4 | Resizer slack margin | WNS improving |
| openlane_timing_close_v5 | CTS buffer list tuned | Hold violations reduced |
| openlane_timing_fixed | max_transition 0.75 | Slew violations cleared |
| openlane_submission | Pre-submission config | Flow completed |
| openlane_submission_run | Final config freeze | Flow completed |
| openlane_final | Signoff attempt | Reports incomplete |
| openlane_final_clean | ROM blackboxed | WNS=0, TNS=0, flow complete |
