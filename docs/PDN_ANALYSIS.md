# PDN Analysis

## Configuration (FINAL_GDSII_1320)

Power delivery uses a full ring on met4/met5 with a standard stripe grid:

- PDN ring: VPWR/VGND on met4/met5
- Vertical stripes: met4, pitch 25 um, width 3.1 um
- Horizontal stripes: met5, pitch 25 um, width 3.1 um
- Standard cell rails: met1, connected via met2 vias

## IR Drop

TritonRoute violations: 0. KLayout DRC violations: 0. RUN_IRDROP_REPORT was set to 0
in FINAL_GDSII_1320, so no extracted IR drop numbers are available. The stripe pitch
and width were chosen based on estimated current density at 100 MHz, 1.8V for roughly
8,500 cells. A re-run with RUN_IRDROP_REPORT=1 is needed for a measured figure.

## EM Check

No EM violations reported by OpenLANE. Power stripe width of 3.1 um is well above the
SKY130HD minimum EM limit at the estimated switching current for this design.

## Antenna Check

DIODE_INSERTION_STRATEGY=4 with RUN_HEURISTIC_DIODE_INSERTION=1 was active in
FINAL_GDSII_1320. The flow inserts sky130_fd_sc_hd__diode_2 cells on nets that
exceed the antenna ratio limit during routing.

The final_summary_report.csv shows antenna_violations=-1, which means the post-route
antenna rule check was skipped in this run, not that zero violations were found. The
diode insertion ran but the verification step did not complete. This is a known gap.
Before any tapeout, RUN_ANTENNA_CHECK=1 must be confirmed active and the check must
pass with a non-negative result.

## Fill and Decap

FILL_INSERTION=1 was active in all runs. Fill cells handle two things: well-tying
every 20 um to prevent latch-up, and metal density uniformity for CMP planarization.
Total placed components: 8,529 — roughly 554 functional cells and 7,975 physical-only
(fill, tap, endcap, diode).
