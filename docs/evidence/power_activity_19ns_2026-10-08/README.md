# Activity-based power and energy per inference at 19 ns (2026-10-08)

Database: the signed-off 19 ns layout p63_19ns_eco (docs/evidence/eco_19ns_2026-10-08). Activity: zero-delay gate-level
simulation of MNIST image 0 on the final netlist (Icarus, cell models from the flow PDK 0fe599b2, -DFUNCTIONAL
-DUNIT_DELAY=#1 as in the Phase 1 harness), 19 ns clock, the normal host protocol (784 pixel writes, start, weight stream,
status polling). A second top-level module (vcd_ctrl.v) finds the start write and the done read on the host bus and dumps
one window per run. Power: OpenROAD report_power at nom_tt (tt_025C_1v80 cells, TT SRAM library, nominal SPEF, the final
SDC) with read_vcd on the window. All five runs classify image 0 as 7 (label 7, golden model 7); start to done is 344,336
clocks with polling, matching the 344,327-clock controller schedule measured in docs/evidence/layer_cycles_2026-10-02.

| phase (clocks) | window | total mW | SRAM macros | sequential | clock tree | combinational | switching | energy uJ |
|---|---|---|---|---|---|---|---|---|
| load (2,144) | +100, 1,800 clocks | 32.623 | 21.953 | 5.716 | 4.606 | 0.350 | 3.028 | 1.329 |
| conv1 (95,992) | +40,000, 2,000 | 33.315 | 21.953 | 5.766 | 4.606 | 0.991 | 3.451 | 60.762 |
| pool1 + pool2 (7,020) | +99,000, 2,000 | 33.247 | 21.953 | 5.711 | 4.606 | 0.979 | 3.360 | 4.434 |
| conv2 (217,316) | +200,000, 2,000 | 33.151 | 21.953 | 5.747 | 4.606 | 0.846 | 3.367 | 136.882 |
| fc1 + fc2 + argmax (21,855) | +330,000, 5,000 | 33.264 | 21.953 | 5.764 | 4.606 | 0.943 | 3.417 | 13.813 |

Compute, start to done: 344,327 clocks = 6.542 ms, 217.2 uJ per inference, 33.20 mW average. With the host transfer
before start (350,621 clocks from reset to the done read, 6.662 ms) and the same average power, about 221 uJ per image;
the transfer phase itself was not windowed.

## Reading

- About 97 % of the power does not depend on activity. The 11 SRAM macros draw 21.953 mW (66.1 %, about 2.0 mW each) in
  every phase: the vendor library charges internal power per clock, independent of chip select. Flip-flop clock pins
  (about 5.7 mW) and the clock tree (4.606 mW) add 31.2 %. Logic switching is 0.35 to 0.99 mW.
- The lever for this design is clock gating (SRAM clock or chip-select gating when a bank is idle, gating of idle register
  banks), not faster logic. There is no clock gating in the current RTL.

## Checks

- Time origin: read_vcd measures activity from time 0, so each window VCD is shifted to start at 0. Without the shift the
  smoke test reported switching 27.3 times too low (518.396 / 19) with warning STA-1452 (smoke_conv1_20000 vs
  vcd_time_origin_fix). All five phase runs: 0 STA-1452 warnings, VCD span equal to window length x 19 ns.
- Two cell-model sets and two conv1 windows agree: Phase 1 models, window at +20,000 (864,018 pins annotated) 33.304 mW;
  flow PDK models, window at +40,000 (207,164 pins annotated) 33.315 mW; difference 0.033 %.

## Limits

- Zero-delay simulation: no glitch power. Typical corner only (nom_tt). One image (the schedule is data independent; the
  data-dependent part, logic switching, is about 3 % of the total).
- Each window stands for its whole phase; pool2 uses the pool1 window and fc2/argmax use the fc1 window (0.14 % of clocks).
- SRAM power is the vendor library model; real SRAM power with chip select low is likely lower.
- The netlist is flat, so the split is by power group (macros, sequential, clock tree, combinational), not by RTL module.
- The testbench's status polling and weight streaming are part of the activity, as with a real host.

Correction, 2026-12-25: this was a unit-delay simulation (-DUNIT_DELAY=#1, REF-06 in docs/DECISIONS.md). Lines 3 and 41 call it zero-delay. One time unit per cell is not real cell timing, so any glitches in it say nothing about glitch power.
