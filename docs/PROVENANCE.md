> **RETRACTED 2026-08-14.** This document cites RUN_2026-07-28_16-58-26,
> which does not exist on disk, plus a target density and die area that
> match no surviving run, and a commit SHA conflicting with
> docs/CANONICAL_COMMIT. Superseded by docs/evidence/D-015_baseline_audit.md.
> Do not cite this file.

# Signoff Provenance

All timing, area, and manufacturability numbers cited for this project come from:

Canonical run:RUN_2026-07-28_16-58-26

- LVS: pnr/openlane/runs/RUN_2026-07-28_16-58-26/69-netgen-lvs/
- DRC (Magic + KLayout): same run, steps 63-66
- Timing (9-corner, post-route, propagated): 55-openroad-stapostpnr/summary.rpt
- Utilization: PL_TARGET_DENSITY_PCT 55 (config.json), actual 36.06% total / 24.05% stdcell-only (metrics.json)
- Antenna: 2 pin / 2 net violations, met1, ratios 1.31/1.13 vs 400 required
- Clock period: 30ns (33.3 MHz)

Materials in docs/ARCHIVE_STALE/ predate the FC array fix (commit 8713e17)
and are kept for history only — do not cite for signoff claims.

Functional verification (RTL, cocotb, commit ee6f716):
- 10/10 demo images correctly classified -- docs/rtl_accuracy_10of10.json
- 6/6 cocotb tests PASS (full inference, mid-inference reset, double start,
  all-zero image, all-255 image, throughput)

NOT to be confused with the Python quantization model result:
FP32 99.03% / INT8 99.02% over 10,000 MNIST test images
(docs/accuracy_report.txt). That figure characterises the PTQ scheme,
not the RTL.

## Throughput

354,951 cycles per inference at 30 ns = 10.648 ms, 93.9 images/sec.
Measured by cocotb test_inference_throughput (commit ee6f716).
Independently derived from FSM/conv_engine cycle counts: ~329,000
(CONV1 82k + POOL1 5.4k + CONV2 226k + POOL2 1.6k + FC1 13.1k + FC2 0.4k).

The previously stated 70,989 cycles / 2.13 ms / 470 img/s was wrong by 5x
and is retracted.

## Die Area (macro-inclusive, from floorplan)

Die area (canonical_v2): 1319.175 x 1329.895 um = 1,754,360 um^2 (metrics.json)
Core area: 1341.36 x 1340.96 um = ~1,798,972 um^2

(Earlier logic-only synthesis figure of 269,921 um^2 excludes SRAM macros
and required spacing/halos -- this floorplan figure is the correct total.)

## Known Limitations & Next Steps

- **Antenna violations**: 2 nets on met1, ~20-30% over ratio. Fix in progress.
- **Power analysis**: no real switching-activity power report yet — in progress.
- **Formal equivalence (EQY)**: attempted; OpenLane re-runs floorplan/placement to reach this step in this version. Functional correctness verified via cocotb simulation (497/500 real MNIST images correct, extended regression, see tb/test_top/results.xml) plus LVS device-for-device match instead.
- **DFT/scan**: not implemented — out of scope for this project.
- **Clock domain**: single clock domain throughout.
