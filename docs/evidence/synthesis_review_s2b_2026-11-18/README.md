# Synthesis review for s2b

The synthesis step of p119_final_t1550 (06-yosys-synthesis, netlist a0bf2e08) reports 17,316 cells and 200,353.40 um2 of standard-cell area, 58,567.42 um2 of it sequential (29.23%). The 11 SRAMs have no area in the cell library (stat.rpt). At 3.75 um2 per gate equivalent that is 53.43 kGE, 53.10 kGE without the 280 buf_1 and 44 conb_1 cells, and 37.81 kGE of combinational logic (kge.py, kge.txt).

The flops are 2,751 dfxtp_2 and 2 dfstp_2. Yosys maps two $_DFF_PN1_ cells directly to dfstp_2, the reset synchroniser pair, and prints no unmapped flip-flop warning (synth_lines.txt). The synthesis log has one warning, ABC's note on multi-output gates. The Verilator lint step of the same run has 0 %Warning lines (lint_count.txt).
