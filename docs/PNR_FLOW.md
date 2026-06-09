# PnR Flow — mnist_cnn_top

## Tool: OpenLANE on SKY130HD
Final GDS produced by run: FINAL_GDSII_1320 (2026-06-03)

## Key Config Parameters

| Parameter | Value | Rationale |
|-----------|-------|-----------|
| CLOCK_PERIOD | 10.0 ns | 100 MHz target |
| SYNTH_STRATEGY | DELAY 1 | Timing closure priority |
| SYNTH_MAX_FANOUT | 6 | Reduces buffer chain depth |
| FP_CORE_UTIL | 45% | Balanced density vs routability |
| PL_TARGET_DENSITY | 0.50 | Allows router slack |
| GRT_ADJUSTMENT | 0.05 | Minimal congestion relief post-ROM-fix |
| CTS_TARGET_SKEW | 150 ps | SKY130HD CTS capability |
| DRT_OPT_ITERS | 64 | Sufficient for violation convergence |

## Iteration History
See docs/CHANGELOG.md for full 14-run iteration log.

## Final GDS
File: submission/mnist_cnn_top.gds (50 MB)
Netlist: submission/mnist_cnn_top.synthesis_preroute.v

## Antenna Violation Analysis
OpenLANE runs antenna checks automatically (RUN_ANTENNA_CHECK=1). Antenna diodes inserted via DIODE_INSERTION_STRATEGY=4 (heuristic). From final_summary_report.csv: antenna_violations=-1 (check skipped in this run). Fill cells and decap cells confirmed inserted — see Total_Physical_Cells count in synthesis report.

## Fill Cell and Decap Insertion
FILL_INSERTION=1 in OpenLANE config. Fill cells (sky130_fd_sc_hd__fill_1, fill_2) inserted to satisfy well-tying rules and meet minimum density requirements on all metal layers. Decap cells (sky130_ef_sc_hd__decap_12, decap_3/4/6/8) inserted for local power supply decoupling. Both are visible in the GDS (docs/layout/gds_full_annotated.png).
