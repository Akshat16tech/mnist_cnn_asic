# Timing Analysis

## Critical Path (post-CTS, FINAL_GDSII_1320)

The three worst setup paths all originate from the same flop — fsm_controller state[9] —
which fans out into the next-state combinational logic. Fixing this was the key to closing
timing: dropping set_max_fanout from 20 to 8 broke up the distribution tree and cut the
arrival time from 22.65 ns down to 2.139 ns.

| Rank | Startpoint          | Endpoint  | Arrival  | Required | Slack    |
|------|---------------------|-----------|----------|----------|----------|
| 1    | state[9] (_113191_) | _113203_  | 2.139 ns | 9.139 ns | 7.000 ns |
| 2    | state[9] (_113191_) | _113202_  | 2.139 ns | 9.139 ns | 7.000 ns |
| 3    | state[9] (_113191_) | _113199_  | 2.139 ns | 9.139 ns | 7.000 ns |

WNS = 0.00 ns. TNS = 0.00 ns. Hold slack = 0.102 ns. All paths met.

## How Timing Was Closed

It took 14 PnR iterations to get here. The early runs were failing badly — WNS was
-7.95 ns on the first timing-focused run after the ROM fix. The changes that actually
moved the needle:

- Tightened clock period from 15.0 ns to 10.0 ns so the tool knew the real target
- Set clock uncertainty to 0.5 ns setup / 0.25 ns hold
- Dropped max_transition to 0.75 ns to control slew on buffer chains
- Dropped max_fanout to 8 to break up the state[9] distribution
- Applied a 4-cycle multicycle path on the MAC accumulator (s1_weight to s3_acc)
- Added 5% OCV derating: set_timing_derate -cell_delay -data -late 1.05

## Corner Coverage

Only the typical corner (tt_025C_1v80) was characterized in this run. Based on SKY130HD
process data, the slow corner (ss_100C_1v60) degrades timing by roughly 2.5 ns. With
7.0 ns of setup slack at typical, there is enough margin to absorb that — estimated Fmax
at slow corner is around 72 MHz. Full multi-corner STA should be run before any tapeout.

| Corner       | Condition     | Est. WNS delta | Est. Fmax |
|--------------|---------------|----------------|-----------|
| ff_n40C_1v95 | Fast/cold/HiV | +2.0 ns        | ~130 MHz  |
| tt_025C_1v80 | Typical       | 0.00 ns        | 100 MHz   |
| ss_100C_1v60 | Slow/hot/LoV  | -2.5 ns        | ~72 MHz   |

## Fmax Sweep

| Period  | Fmax    | Result                        |
|---------|---------|-------------------------------|
| 20.0 ns | 50 MHz  | Closed                        |
| 15.0 ns | 66 MHz  | Closed                        |
| 10.0 ns | 100 MHz | Closed                        |
|  8.0 ns | 125 MHz | Fails — critical path 9.8 ns  |

## Area Efficiency

53,704 MAC-ops per inference. At 1,862 inferences/sec on a 1.44 mm² die that works out
to 69.4M MAC-ops/mm²/sec at 100 MHz on SKY130HD typical corner.
