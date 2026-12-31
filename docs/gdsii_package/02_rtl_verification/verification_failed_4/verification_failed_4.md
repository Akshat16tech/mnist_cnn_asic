# RTL verification, failed 4: test_pool failed 3 of 5 because its monitor filed the last writes under the next state, 2026-10-21

Entry:    pooling monitor filed the last writes late (docs/journal/DEBUG_JOURNAL.md), classed major failure
Date:     2026-10-21
Record:   docs/journal/DEBUG_JOURNAL.md, entry D-068, quoted below (other entries named in [brackets])
Final:    verification_passed

## Result
The monitor dropped them, and the conv1 and conv2 checks reported mismatches on exactly those addresses.

## Cause
tb/test_pool/test_pool.py sorted every feature_buffer write by the FSM state in the same cycle. The requantizer writes land two cycles after the FSM issues them (the three-stage requantizer in fsm_controller.v), so the last conv1 writes, addresses 5406 and 5407, arrive with the FSM already in state 3 (POOL1), and the last conv2 writes, 1934 and 1935, in state 5 (POOL2). The RTL was right: the same writes are in the buffer, and test_top matches the golden digit on all 50 images.

## Change
The fix is in the test. A write is filed under the last conv state if it lands within 16 cycles after that state. test_pool 5/5 after the change (71ba355).

## Full entry from the record

tb/test_pool/test_pool.py sorted every feature_buffer write by the FSM state in the same cycle. The requantizer writes land two cycles after the FSM issues them (the three-stage requantizer in fsm_controller.v), so the last conv1 writes, addresses 5406 and 5407, arrive with the FSM already in state 3 (POOL1), and the last conv2 writes, 1934 and 1935, in state 5 (POOL2). The monitor dropped them, and the conv1 and conv2 checks reported mismatches on exactly those addresses.

The RTL was right: the same writes are in the buffer, and test_top matches the golden digit on all 50 images. The fix is in the test. A write is filed under the last conv state if it lands within 16 cycles after that state. test_pool 5/5 after the change (71ba355).

## Files

tool.png   real lines of the fixed test monitor: a write up to 16 cycles after a conv phase is filed under that phase
plot.svg   not drawn: the record gives no before and after pair to plot

## Rerun on 2026-12-30 (both versions unpacked from git into /tmp, repo untouched)

| version | commit | result (run.log) |
|---|---|---|
| pool_monitor_old | 71ba355^ (old monitor) | TESTS=5 PASS=2 FAIL=3 |
| pool_monitor_new | 71ba355 (fixed monitor) | TESTS=5 PASS=5 FAIL=0 |

Old monitor: captured conv1=5406 conv2=1934; "conv1 capture incomplete: 5406 of 5408" and "conv2 capture incomplete: 1934 of 1936", the addresses the entry names (5406, 5407 and 1934, 1935).
The rerun matches the record. Simulator: Icarus Verilog through cocotb (make WAVES=1).

| file | what | sha256 |
|---|---|---|
| tool_rerun.png | test summaries and failure lines of both run.log files | 436235b05fb731a0 |
| plot_rerun.svg | pass and fail counts parsed from the TESTS= lines | e712914fbc26003c |
| run logs | pool_monitor_old/run.log (c0cd1025145db5ac), pool_monitor_new/run.log (1c3d07c08bac7b4a) | |

## Source

| file | taken from | sha256 |
|---|---|---|
| test_pool.py | repo at 3a3fd70: tb/test_pool/test_pool.py | 45f5c7d03a40533d |
| tool.png | rendered from the lines above | 27f667d691faed42 |
| record entry text | repo at 3a3fd70: docs/journal/DEBUG_JOURNAL.md | bbd1d4ce2b41395d |
