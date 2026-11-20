# MAC efficiency on the RTL of record

tb/test_top/test_layer_cycles.py, run once on image 0 with the RTL of record (Verilator, the build in tb/test_top), wrote layer_cycles.json:

| State | Clocks |
|---|---|
| LOAD | 2,449 |
| CONV1 | 95,992 |
| POOL1 | 5,414 |
| CONV2 | 217,316 |
| POOL2 | 1,606 |
| FC1 | 24,369 |
| FC2 | 470 |
| ARGMAX | 11 |
| Start to done | 347,627 |

FC1 waits 11,121 clocks in SUB_START for weight bytes, FC2 10 (fc_sub_start_wait_clocks).

Against layer_cycles_2026-10-02 (344,327 clocks on the earlier RTL), CONV1, CONV2, POOL1, POOL2, FC2 and ARGMAX are unchanged. LOAD is 305 clocks longer and FC1 2,995 longer, and the FC1 wait for weights is also 2,995 longer (8,126 to 11,121), so the whole FC1 change is time spent waiting for the weight stream.

The network has 201,184 MACs (layer_cycles_2026-10-02). Over 347,627 clocks that is 0.579 MAC per clock, 11.6 % of the 5 MAC units. FC1 does 12,800 MACs in 24,369 clocks, 0.525 per clock. The two convolutions take 90.1 % of the clocks and CONV2 alone 62.5 %.
