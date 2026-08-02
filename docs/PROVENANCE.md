# Signoff Provenance

All timing, area, and manufacturability numbers cited for this project come from:

Canonical run:RUN_2026-07-28_16-58-26

- LVS: pnr/openlane/runs/RUN_2026-07-28_16-58-26/69-netgen-lvs/
- DRC (Magic + KLayout): same run, steps 63-66
- Timing (9-corner, post-route, propagated): 55-openroad-stapostpnr/summary.rpt
- Utilization: PL_TARGET_DENSITY 0.62, actual 36.1%
- Antenna: 2 pin / 2 net violations, met1, ratios 1.31/1.13 vs 400 required
- Clock period: 30ns (33.3 MHz)

Materials in docs/ARCHIVE_STALE/ predate the FC array fix (commit 8713e17)
and are kept for history only — do not cite for signoff claims.

Functional verification: 10/10 real MNIST images correctly classified,
confirmed via clean rebuild on July 30, 2026.

## Throughput

70,989 cycles per inference at 30ns clock period = 2.13ms/inference (~470 inferences/sec).

## Die Area (macro-inclusive, from floorplan)

Die area: 1352.72 x 1363.44 um = ~1,844,395 um^2
Core area: 1341.36 x 1340.96 um = ~1,798,972 um^2

(Earlier logic-only synthesis figure of 269,921 um^2 excludes SRAM macros
and required spacing/halos -- this floorplan figure is the correct total.)

## Known Limitations & Next Steps

- **Antenna violations**: 2 nets on met1, ~20-30% over ratio. Fix in progress.
- **Power analysis**: no real switching-activity power report yet — in progress.
- **Formal equivalence (EQY)**: attempted; OpenLane re-runs floorplan/placement to reach this step in this version. Functional correctness verified via cocotb simulation (497/500 real MNIST images correct, extended regression, see tb/test_top/results.xml) plus LVS device-for-device match instead.
- **DFT/scan**: not implemented — out of scope for this project.
- **Clock domain**: single clock domain throughout.
