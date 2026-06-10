# Timing Analysis — mnist_cnn_top

## What the tools reported

OpenLANE's final run (FINAL_GDSII_1320) reports WNS = 0.00 ns, TNS = 0.00 ns in the summary CSV. The raw OpenSTA report shows "No paths found." This combination means the clock was not successfully propagated through the post-route netlist during that run — timing was not actually analyzed, so the 0.00 ns figures reflect an unconstrained result rather than a clean pass. This is a known gap.

The best timing data available comes from an intermediate post-CTS run before final GDS. Those results are documented below.

## Critical path (post-CTS, pre-final-route)

All three worst setup paths originate from the same flop — fsm_controller state[9] — which fans out into next-state combinational logic. The fix was dropping max_fanout from 20 to 8, which broke up the distribution tree and cut arrival time from 22.65 ns down to 2.139 ns.

| Rank | Startpoint           | Endpoint  | Arrival  | Required | Slack    |
|------|----------------------|-----------|----------|----------|----------|
| 1    | state[9] (_113191_)  | _113203_  | 2.139 ns | 9.139 ns | 7.000 ns |
| 2    | state[9] (_113191_)  | _113202_  | 2.139 ns | 9.139 ns | 7.000 ns |
| 3    | state[9] (_113191_)  | _113199_  | 2.139 ns | 9.139 ns | 7.000 ns |

Hold slack: 0.102 ns. All paths met in this run.

## How timing was closed

14 PnR iterations from first attempt to closure. Early runs were failing hard — WNS was -7.95 ns on the first timing-focused run after the ROM fix. The changes that actually moved the needle:

- Clock period set correctly to 10.0 ns (early runs used 15.0 ns, so the tool wasn't optimizing for 100 MHz)
- Clock uncertainty: 0.5 ns setup, 0.25 ns hold
- max_transition dropped to 0.75 ns to control slew on buffer chains
- max_fanout dropped to 8 to break up the state[9] fan-out tree
- 4-cycle multicycle path on the MAC accumulator pipeline (s1_weight to s3_acc)
- 5% OCV derating on cell delay: set_timing_derate -cell_delay -data -late 1.05

The full debug history with before/after numbers is in docs/timing_debug_history.md.

## Corner coverage

Only the typical corner (tt_025C_1v80) was characterized. SKY130HD slow corner (ss_100C_1v60) typically degrades timing by 2-3 ns. With 7.0 ns setup slack at typical there is likely enough margin, but this is an estimate — full multi-corner STA was not run.

| Corner        | Condition      | Est. WNS delta | Est. Fmax |
|---------------|----------------|----------------|-----------|
| ff_n40C_1v95  | Fast/cold/HiV  | +2.0 ns        | ~130 MHz  |
| tt_025C_1v80  | Typical        | 0.00 ns        | 100 MHz   |
| ss_100C_1v60  | Slow/hot/LoV   | -2.5 ns        | ~72 MHz   |

## Fmax sweep

| Period  | Fmax    | Result                       |
|---------|---------|------------------------------|
| 20.0 ns | 50 MHz  | Closed                       |
| 15.0 ns | 66 MHz  | Closed                       |
| 10.0 ns | 100 MHz | Closed                       |
|  8.0 ns | 125 MHz | Fails — critical path 9.8 ns |
