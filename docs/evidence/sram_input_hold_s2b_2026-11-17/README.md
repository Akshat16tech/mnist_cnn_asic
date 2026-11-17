# SRAM input hold of s2b at the fast corners, base and final

STA as in vclk_host_s2b_2026-11-17. final: s2b, flow step 09 odb and step 10 SPEF. base: pnr/openlane/runs/p119_final_t1550, its final odb (sha256 a310ed8e3d6a05cf) and SPEF. min_ff and max_ff, each with the TT and the estimate SRAM liberty (8 runs).
For each of the 11 SRAMs: worst hold on addr, din, csb and web (wmask0 is tied and has no path), the cell driving clk0 and clk1, and the clock arrival there (table.txt).
All SRAM input hold is positive in all 8 runs. Worst on s2b: +0.1401 ns (min_ff, estimate, u_weight_buf.g_sram[1] csb). Worst on the base: +0.1162 ns (min_ff, estimate, u_img_buf addr).
Five SRAM clock pins arrive later on s2b than on the base by more than 0.14 ns: u_feat_buf.g_sram[2] clk0, g_sram[3] clk0 and clk1, g_sram[4] clk0, g_sram[5] clk0; +0.1485 to +0.1680 ns at min_ff and +0.1742 to +0.2095 ns at max_ff. Every other SRAM clock pin moves +0.046 to +0.087 ns (clock_and_hold_delta.txt).
Lowest SRAM input hold at those four SRAMs on s2b: +0.3237 ns at min_ff and +0.3607 ns at max_ff, estimate liberty. Largest loss against the base: u_feat_buf.g_sram[2], 0.1407 ns at min_ff and 0.1530 ns at max_ff.
