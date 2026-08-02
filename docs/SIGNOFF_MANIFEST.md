# Signoff Manifest — MNIST CNN ASIC (SKY130)

Canonical run: RUN_2026-07-28_16-58-26

| Category | Result |
|---|---|
| Functional correctness | 497/500 (99.4%) on extended regression, consistent with documented 99.02% INT8 baseline. 3 mismatches, all visually-similar digit confusions (5/3, 5/9) -- consistent with expected quantization noise, not a functional defect. Plus 3x independent 10/10 clean rebuilds. |
| Per-layer bit-exactness | Not independently re-confirmed (see Known Limitations) |
| LVS | PASS -- 27,583 devices matched, device-for-device |
| DRC (Magic + KLayout) | PASS, both tools |
| Setup timing | 0 violations, 9 corners. WNS +2.749ns @ max_ss_100C_1v60. TNS 0. |
| Hold timing | 0 violations, 9 corners. WNS +0.0762ns @ max_ff_n40C_1v95. TNS 0. |
| Fmax | 33.3 MHz (30ns period) |
| Die area | 1,844,353 um^2 (1.84 mm^2) |
| Core area | 1,798,710 um^2 |
| Utilization | 54.3% |
| Throughput | 2.13 ms/inference (~470 inferences/sec) |
| Antenna | 2 residual violations, met1, ratios 1.31/1.13. Diode-insertion fix identified, not yet applied. |
| Power | 11.56 mW total (nom corner) -- 64% dynamic switching, 36% clock, negligible leakage. OpenSTA default-activity estimate; SRAM macro power not included (blackboxed, no liberty model). |
| DFT/Scan | Not implemented -- out of scope |
| Clock domains | 1 -- no CDC |
| Routing congestion | Peak 11.84% (met1), total 8.11%. Zero overflow on all layers. |
| Formal equivalence (EQY) | Attempted, not completed (tool-version limitation) |
| Disconnected pins | 22, all s_wdata[10:31] -- upper unused bits of the 32-bit AXI write-data bus (payload only needs 10 bits: pixel values 0-255 + control). 0 critical. |
