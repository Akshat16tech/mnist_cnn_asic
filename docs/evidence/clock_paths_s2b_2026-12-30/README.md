# Clock path to the earliest and to the last sink at max_ss

OpenSTA on p119_final_t1550_s2b: step 09 ODB, step 10 max SPEF, ss_100C_1v60 cells, SRAM library TT, syn/constraints_t1550.sdc. paths.tcl reports a hold path into the address pins of each SRAM, because its capture clock is the late clock path to the SRAM clock pin.

| Sink | Buffers | Arrival (ns) |
|---|---|---|
| u_feat_buf.g_sram[6].u_sram/clk1, the earliest of 2,775 | 6 | 2.7072 |
| u_feat_buf.g_sram[4].u_sram/clk0, the last | 6 and eco_s65 | 3.3938 |

The arrivals are those of clock_tree_s2b_2026-11-17/run/sram_pin_latency.txt. The spread is 0.6866 ns. After the sixth buffer the two paths are 0.1560 ns apart, at 2.6931 and 2.8491 ns. The earliest sink then has 0.0141 ns of wire. The last one has eco_s65 and its wire, 0.5447 ns.
