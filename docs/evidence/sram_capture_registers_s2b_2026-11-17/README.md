# SRAM read-data capture registers of s2b

Final netlist: 24 flops capture SRAM read data on every clock with no enable: img_rd_data_w[7:0] (image buffer), act_rd_data_w[7:0] (feature buffer) and u_conv.rom_data[7:0] (weight buffer). RTL: rtl/memory/image_buffer.v line 61, feature_buffer.v line 81, weight_buffer.v line 76 (always @(posedge clk) rd_data <= raw_data); lines 59, 79 and 74 are the variant that holds the last value when read data is X.
Deposit runs of 4 Nov (all 0s, then all 1s, SDF, max_ss, 15.5 ns, image 0, both MATCH with 0 timing violations; runs.log, result.csv): the 16 image and feature capture registers (cells _29770_ to _29785_) are in the deposit list and are X again after release (dvx16_v1.txt, every D is x).
Result for these 16: not testable by deposit. Each reloads its D on every clock and the SRAM model drives read data X on cycles without a read, so a deposited value lasts until the next clock edge.
u_conv.rom_data: cells and their mentions in the deposit testbench are in rom_data_cells.txt.
What does test these registers: every read result is used one clock after the SRAM read, and the RTL 4-state runs and the 8 SDF runs of 3 Nov give the expected digit with no X reads.
