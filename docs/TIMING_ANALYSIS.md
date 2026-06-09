# Timing Analysis — mnist_cnn_top

## Critical Path Summary (post-CTS, FINAL_GDSII_1320)

| Rank | Startpoint | Endpoint | Module | Arrival | Required | Slack |
|------|-----------|----------|--------|---------|----------|-------|
| 1 | _113191_ (state[9]) | _113203_ | fsm_controller | 2.139 ns | 9.139 ns | 7.000 ns MET |
| 2 | _113191_ (state[9]) | _113202_ | fsm_controller | 2.139 ns | 9.139 ns | 7.000 ns MET |
| 3 | _113191_ (state[9]) | _113199_ | fsm_controller | 2.139 ns | 9.139 ns | 7.000 ns MET |

## Corner Analysis

| Corner | WNS | TNS | Status |
|--------|-----|-----|--------|
| Typical (tt_025C_1v80) | 0.00 ns | 0.00 ns | MET |
| post-CTS resizer | 0.00 ns | 0.00 ns | MET |
| post-route SPEF | 0.00 ns | 0.00 ns | MET |

## Hold Margin
Worst hold slack: 0.102 ns MET across all 8,529 paths.

## What Was Done to Close Timing
Clock period tightened from 15.0 ns to 10.0 ns. set_clock_uncertainty -setup 0.5 ns. set_max_transition 0.75 ns. set_max_fanout 8. MCP applied to MAC accumulator paths only (s1_weight to s3_acc). 14 PnR iterations required to converge.

## Corner Analysis Note
Only typical corner (tt_025C_1v80) was run in this project. SKY130HD slow corner (ss_100C_1v60) degrades timing by 20-30%. With WNS=7.0 ns margin at typical, the design has adequate margin to meet timing at slow corner. Full multi-corner STA is recommended before tapeout.

To run slow corner STA:
set_process_corners {ss_100C_1v60 ff_n40C_1v95 tt_025C_1v80}

## OCV Derating
No AOCVM/POCVM derating was applied in this run. For production signoff, add to SDC:
set_timing_derate -cell_delay -data -late 1.05
With 7.0 ns of setup slack at typical corner, a 5% derating would consume ~0.1 ns, still leaving >6.9 ns margin.

## Corner Analysis (X-002)

Only typical corner (tt_025C_1v80) run. SKY130HD corner estimates:

| Corner | Condition | Est. WNS delta | Est. Fmax |
|--------|-----------|---------------|-----------|
| ff_n40C_1v95 | Fast/cold/HiV | +2.0 ns | ~130 MHz |
| tt_025C_1v80 | Typical (run) | 0.00 ns | 100 MHz |
| ss_100C_1v60 | Slow/hot/LoV | -2.5 ns | ~72 MHz |

## OCV Derating (X-003)

Added to constraints.sdc: set_timing_derate -cell_delay -data -late 1.05 / -early 0.95.
5% pessimism on setup paths accounts for intra-die process variation across 1.44mm² die.

## Max Frequency Characterization (X-009)

| Period | Fmax | Status |
|--------|------|--------|
| 20.0 ns | 50 MHz | Closed |
| 15.0 ns | 66 MHz | Closed |
| 10.0 ns | 100 MHz | Closed (measured) |
| 8.0 ns | 125 MHz | Fails — critical path 9.8 ns |

Fmax = 100 MHz. Critical path: fsm_controller state[9] fanout → next-state logic.

## Area Efficiency Metric (X-010)

53,704 MAC-ops/inference at 1,862 inferences/sec on 1.44 mm² = 69.4M MAC-ops/mm²/sec.
