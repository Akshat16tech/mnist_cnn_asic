# Shadow checker fault injection (s2b RTL)

The RTL carries shadow checkers that print `SHADOW MISMATCH <name>` when a value disagrees with
an independent recomputation. `run_fi.sh` runs the 4-state RTL test (`tb/test_rtlx`) on image 340
once per line of `faults.txt`. For each run, `fi_template.v` becomes `fi_probe.v`, which forces
one signal to a wrong value between the two times on its line. `fi.out` has one line per fault:
the first SHADOW MISMATCH line and how many there were.

| Fault | Forced signal | Value | Expected checker | Caught first by | SHADOW lines |
|---|---|---|---|---|---|
| FI1 | u_fsm.base_r | 13'd7 | ctrl base | ctrl base | 1 |
| FI2 | u_fsm.rq_x | 1000000 | requant conv lane | requant conv lane | 1 |
| FI3 | u_fsm.rq_x | 1000000 | requant fc1 | requant fc1 | 1 |
| FI4 | u_fsm.act_wr_data | 8'd99 | requant pipe | requant pipe | 1 |
| FI5 | u_conv.chan_wrom_off | 16'd5 | conv wrom | conv wrom | 1 |
| FI6 | u_conv.chan_base_addr | 13'd3 | conv base | conv base | 1 |
| FI7 | u_conv.off_img | 0 | conv prefetch | conv prefetch | 1 |
| FI8 | w_full_r | 1'b0 | w_block | w_block | 39 |
| FI9 | pool_wr_en_r | 1'b1 | write collision | write collision | 1 |

All 9 faults were caught first by the checker they were aimed at. Under FI8 image 340 still
came out as digit 3, so a digit check alone would have missed it.

`excerpts/` holds each run's force probe (`fiN_probe.txt`) and its SHADOW and RESULT lines
(`fiN_excerpt.txt`, at most 60 lines). The full simulation logs, about 28 MB each, are kept
outside the repo.
