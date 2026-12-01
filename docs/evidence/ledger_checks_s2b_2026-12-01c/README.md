# Ledger checks on the s2b record, 1 Dec, batch b34

ledger_b34.txt is a read-only check written on 1 Dec 2026 at 20:15 with the repository at 83f60db, on the final netlist (sha256 23871c2910780f15), the synthesis netlist (a0bf2e0802fbd65d) and the final DEF of p119_final_t1550_s2b. Paths are repo-relative or ~/. DONE means the file settles the item; DISCLOSE means the file gives a number to state as it is.

5 IDs: 1 DONE, 4 DISCLOSE, 0 OPEN.

| ID | Verdict | Number | File:line |
|---|---|---|---|
| X1 | DONE | All 9 sta.log files: 243 unannotated drivers, 0 partially unannotated. The 9 filter_unannotated.log files are identical (497 lines, sorted sha256 prefix 6e6f3f43be83). The log lists each pin twice (dout0 176, clkload 222, tie 88 lines), so 88 + 111 + 44 = 243, equal to the 88 SRAM dout0 pins, 111 CTS clock-load outputs and 44 tie outputs in em_signal_clock_s2b_2026-11-22/README.md:14. A pin-by-pin match against bad.tsv was not run | ledger_b34.txt:4-31, 48 |
| PL11 | DISCLOSE | hold_attribution_s2b_2026-11-20/README.md: 2,810 hold cells (:3) = 2,697 flop to flop, 96.0 % (:9), 89 input port to flop, 3.2 % (:10), 24 flop to SRAM input, 0.9 % (:11); all 24 end on u_img_buf; by endpoint module u_conv 1,283, u_fsm 640, u_axi 167, u_fc 154 (:13); hold buffers are 45.8 % of 6,142 repair buffers (:26). The other repair buffers by reason (repair_steps.txt) were not read | ledger_b34.txt:74-86 |
| P18 | DISCLOSE | The final DEF has no BLOCKAGES section: 0 placement blockages, 0 cells inside one. Config: FP_MACRO_HORIZONTAL_HALO 10, FP_MACRO_VERTICAL_HALO 10.69, FP_PDN_HORIZONTAL_HALO and FP_PDN_VERTICAL_HALO 10, MACRO_PLACEMENT_CFG null. Cells within the macro halos were not counted | ledger_b34.txt:88-101 |
| P10 | DISCLOSE | Table below: the input pins face their driver centroid for 9 of 11 SRAMs (u_img_buf and weight bank 0 are driven from the adjacent pin side); dout1 faces its loads for 11 of 11. docs/FLOORPLAN.md:13-23 lists the orientations; no reason is stated there or in pd_details_s2b_2026-11-26 | ledger_b34.txt:103-157 |
| Y7 | DISCLOSE | The RTL declares wbank_0 to wbank_3 and act_bank as [0:8] (conv_engine.v:72-76) and fc2_buf as [0:9] (fsm_controller.v:107); the synthesis and final netlists hold flops for indices 0 to 15 of each. Tails: 5 x 7 x 8 = 280 plus 6 x 32 = 192, so 472 flops = 17.1 % of 2,753 flops; about 9,449 um2 in the final netlist = 3.2 % of the 295,468 um2 standard-cell area (design__instance__area__stdcell, place_route_checks_s2b_2026-12-01/check_pl10_s2b.txt:5). Cause (4-bit index registers, conv_engine.v:125-128) inferred; whether the tails are read is not assessed; next revision item | ledger_b34.txt:159-206 |

## P10 per macro

Pin sides come from the SRAM LEF pin rectangles (in N orientation port 0 is on the south and west sides, port 1 on the north and east), flipped for the placed orientation. Directions run from the macro centre to the centroid of the cell origins, named by the larger of dx and dy (um). ledger_b34.txt:119-129.

| SRAM | Orient | Origin (um) | Input pins by side | Input drivers (31 cells) | dout1 side | dout1 loads |
|---|---|---|---|---|---|---|
| u_feat_buf.g_sram[0] | N | 70.38, 75.97 | south 12, west 9, east 8, north 3 | south (dx -23, dy -94) | north | north, 8 cells |
| u_feat_buf.g_sram[1] | N | 70.38, 560.13 | south 12, west 9, east 8, north 3 | south (dx -9, dy -107) | north | north, 10 cells |
| u_feat_buf.g_sram[2] | N | 70.38, 1049.73 | south 12, west 9, east 8, north 3 | south (dx -13, dy -124) | north | north, 8 cells |
| u_feat_buf.g_sram[3] | FS | 70.38, 1531.17 | north 12, west 9, east 8, south 3 | north (dx -24, dy 92) | south | south, 8 cells |
| u_feat_buf.g_sram[4] | FN | 1558.02, 75.97 | south 12, east 9, west 8, north 3 | south (dx 18, dy -94) | north | north, 8 cells |
| u_feat_buf.g_sram[5] | FN | 1558.02, 560.13 | south 12, east 9, west 8, north 3 | south (dx 18, dy -111) | north | north, 14 cells |
| u_feat_buf.g_sram[6] | FN | 1558.02, 1049.73 | south 12, east 9, west 8, north 3 | south (dx 10, dy -124) | north | north, 9 cells |
| u_feat_buf.g_sram[7] | S | 1558.02, 1531.17 | north 12, east 9, west 8, south 3 | north (dx 12, dy 99) | south | south, 8 cells |
| u_img_buf | FS | 1061.22, 1531.17 | north 12, west 9, east 8, south 3 | west (dx -78, dy 22) | south | south, 8 cells |
| u_weight_buf.g_sram[0] | N | 565.80, 95.01 | south 12, west 9, east 8, north 3 | east (dx 99, dy -89) | north | north, 14 cells |
| u_weight_buf.g_sram[1] | N | 1061.22, 95.01 | south 12, west 9, east 8, north 3 | south (dx -47, dy -103) | north | north, 13 cells |

## Files

- ledger_b34.txt: copy of ~/s_231/ledger_b34.txt, unchanged. Lines that call ~/s_231/b34_p10.py, b34_p18.py and b34_y7.py (with b34_lib.py) show the output of those helper scripts; the scripts are not in this folder.
- MANIFEST.sha256: sha256 of every other file in this folder.
