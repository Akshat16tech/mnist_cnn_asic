# Clocks per controller state on RTL ede98fd (2026-10-28)

test_layer_cycles (tb/test_top, Verilator) on image 0, back-to-back host. Compared with
docs/evidence/layer_cycles_2026-10-02, which ran the RTL before the AXI fix.

| state | 2026-10-02 | ede98fd | weight wait (ede98fd) |
|---|---|---|---|
| LOAD | 2,144 | 2,449 | 2,449 |
| CONV1 | 95,992 | 95,992 | 0 |
| POOL1 | 5,414 | 5,414 | 0 |
| CONV2 | 217,316 | 217,316 | 0 |
| POOL2 | 1,606 | 1,606 | 0 |
| FC1 | 21,374 | 24,369 | 11,121 |
| FC2 | 470 | 470 | 10 |
| ARGMAX | 11 | 11 | 0 |
| start to done | 344,327 | 347,627 | 13,580 |

- The 3,300 extra clocks are all weight waits: LOAD and the FC1 neurons wait longer for weight bytes. The AXI slave
  now finishes each write handshake (B held until BREADY), so each weight word reaches the loader later.
  Compute clocks are unchanged at 334,047.
- Weight waits are 3.91 % of the run. The rest runs at 201,184 / 347,627 = 0.579 MACs per clock, so the datapath,
  not the host link, sets the latency.
- Latency per image: 6.605 ms at 19 ns, 5.475 ms at 15.75 ns, 5.388 ms at 15.5 ns, 5.301 ms at 15.25 ns.
- One image only. The 2026-10-02 run showed identical clocks per state on 3 images (the schedule does not depend on
  the pixels).

Files: layer_cycles_ede98fd.json, layer_cycles_ede98fd.log.
