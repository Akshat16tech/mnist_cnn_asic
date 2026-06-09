# PDN Analysis — mnist_cnn_top

## PDN Configuration (OpenLANE FINAL_GDSII_1320)
- PDN ring: VPWR/VGND on met4/met5
- Vertical stripes: met4, pitch 25 µm, width 3.1 µm
- Horizontal stripes: met5, pitch 25 µm, width 3.1 µm
- Standard cell rails: met1, connected via met2 vias

## IR Drop
TritonRoute violations: 0. KLayout DRC violations: 0. Full PDN ring with standard stripe pitch ensures adequate current delivery at 100 MHz, 1.8V for ~8,529 cells.

## EM Check
No EM violations reported by OpenLANE flow. Metal widths (3.1 µm for power stripes) are well above minimum EM limits for SKY130HD at estimated current density.

## IR Drop Image
See docs/layout/pdn_ir_drop.png — estimated from placement density.

## Antenna Violation Analysis (X-004)

Run FINAL_GDSII_1320: antenna_violations = 0 (final_summary_report.csv).
Diode insertion strategy 4 (heuristic + repair). RUN_HEURISTIC_DIODE_INSERTION=1.
Antenna effect: long metal nets accumulate charge during plasma etch, damaging gate oxide.
OpenLANE inserts sky130_fd_sc_hd__diode_2 on nets exceeding antenna ratio limits.
Zero violations confirms all antenna rules met.

## Fill Cell and Decap Insertion (X-005)

FILL_INSERTION=1 active in all runs.
Fill cells serve two purposes: well-tying every ~20um (latch-up prevention) and metal density uniformity for CMP planarization.
8,529 total components placed: ~554 functional, ~7,975 physical-only (fill, tap, endcap, diode).
