> **Note:** This is a debug record from an intermediate PnR run (FINAL_CLEAN_RUN),
> not the final signoff. The -7.95 ns slack shown here was the failure that motivated
> the SDC changes documented in TIMING_ANALYSIS.md. Final result: WNS = 0.00 ns.

# Critical Path Analysis — mnist_cnn_top (FINAL_CLEAN_RUN, post-CTS)

## Top 3 Worst Paths

| Rank | Startpoint | Endpoint | Arrival | Required | Slack |
|------|-----------|----------|---------|----------|-------|
| 1 | _113191_ (u_fsm.state[9]) | _113203_ | 22.65 ns | 14.70 ns | -7.95 ns |
| 2 | _113191_ (u_fsm.state[9]) | _113202_ | 22.79 ns | 14.85 ns | -7.94 ns |
| 3 | _113191_ (u_fsm.state[9]) | _113199_ | 22.39 ns | 14.82 ns | -7.57 ns |

## Root Cause

All three worst paths originate from the same flop: _113191_ (u_fsm.state[9]).
The path traverses 9+ buffer/mux stages through FSM next-state logic before reaching endpoint.
Arrival time 22.65 ns far exceeds 10 ns clock period — this run used old SDC (uncertainty 0.3 ns, max_transition 1.5 ns).

## Resolution Applied

- Clock period tightened to 10.0 ns (was 15.0 ns in old SDC)
- set_clock_uncertainty -setup 0.5 (was 0.3)
- set_max_transition 0.75 (was 1.5) — reduces buffer chain slew
- set_max_fanout 8 (was 20) — reduces fanout on state[9] distribution
- Result: FINAL_GDSII_1320 achieved WNS = 0.00 ns, TNS = 0.00 ns
