# Ledger checks on the s2b record, 1 Dec, batch b33

ledger_b33.txt and ledger_b33b.txt are read-only checks written on 1 Dec 2026 at 19:33 and 19:51 with the repository at 926249f; ledger_b33c.txt (P3 grid, STA-NL) was written in the same way before this folder was staged. Paths are repo-relative or ~/. DONE means the file settles the item; DISCLOSE means the file gives a number to state as it is; RECORDED marks a fact that is not an issue-list ID.

35 IDs: 25 DONE, 10 DISCLOSE, 0 OPEN.

| ID | Verdict | Number | File:line |
|---|---|---|---|
| L1, L13, L15, L20 | DONE | 15 Verilator 5.048 warnings, all in the SRAM simulation model rtl/sram_models (BLKSEQ 10, STMTDLY 2, ASSIGNDLY 2, UNUSEDPARAM 1); 0 in the synthesizable RTL; 0 with waivers. -Wall is recorded in ledger_checks_s2b_2026-11-30/README.md:32; the log holds no command line | ledger_b33b.txt:119-161; ledger_b33.txt:361-366 |
| L2 | DONE | weights and activations from randint(-128, 127) in test_conv.py:71-73, test_fc.py:85-86, test_mac.py:221-222; lint as L1 | ledger_b33.txt:368-377 |
| L3 | DONE | the only >>> (fsm_controller.v:192) acts on reg signed [63:0] product (:183) in the reference function compiled under ADDR_SHADOW; the hardware takes bits [54:23] of the signed product (:201-205) | ledger_b33b.txt:3-38; ledger_b33.txt:62-67 |
| L9 | DONE | SRAM clk0 and clk1 tied to clk (feature_buffer.v:57, 66; image_buffer.v:39, 48; weight_buffer.v:52, 61); 0 inverted clocks | ledger_b33.txt:69-79 |
| L12 | DISCLOSE | 1 initial block, bias_rom.v:21 (ROM contents) | ledger_b33.txt:81-84 |
| L17 | DONE | 3 negedge, all in the SRAM simulation model (lines 110, 120, 128); 0 in the design RTL | ledger_b33.txt:86-91 |
| L18 | DISCLOSE | X-mask (^raw_data) === 1'bx in feature_buffer.v:78-79, image_buffer.v:58-59, weight_buffer.v:73-74, simulation only; SRAM model lines 79 and 99; 0 casez or casex | ledger_b33.txt:93-103 |
| L19, S4 | DISCLOSE | 88 disconnected pins = 11 SRAMs x 8 dout0 bits (_NC1 to _NC88), each net only on its SRAM pin; design__disconnected_pin__count 88, critical 0 | ledger_b33.txt:285-297, 351-353 |
| C1 | DONE | 4 'not found' per sta.log at 9 corners, all physical-only cells made black boxes (tapvpwrvgnd_1, decap_12, fill_1, fill_2) | ledger_b33.txt:105-128 |
| C4, K3 | DONE | all 22 SRAM clock pins reach clk through 6 or 7 clkbuf cells, 0 inverting; 5 through the ECO nets eco_s65 to eco_s69 | ledger_b33.txt:259-281 |
| C5 | DONE | clk 15.5 ns on port clk; virtual vclk_host 15.5 ns; 0 generated clocks | ledger_b33.txt:151-187 |
| C6 | DONE | 0 set_clock_groups; vclk_host models the host copy of clk | ledger_b33.txt:151-187 |
| C7 | DONE | 1 exception in each SDC, set_false_path -from rst, with its reason in the comment above it; final SDC lines 190 to 191 | ledger_b33b.txt:40-78 |
| C11 | DISCLOSE | PnR and signoff SDC differ only in max_transition 0.6 and 0.75 and max_fanout 10 and 16 (lines 56 to 58) and the header; both keep stale 19 ns comments at lines 7, 8, 15, 17, 18 | ledger_b33b.txt:80-111 |
| C13 | DONE | clock uncertainty setup 0.5 ns, hold 0.25 ns in both SDCs and the final SDC | ledger_b33.txt:11, 162-163, 172-173, 182-183 |
| C14 | DONE | 0 'unsupported' or 'unknown' in 18 STA logs | ledger_b33.txt:130-149 |
| C15 | DONE | synthesis netlist a0bf2e08 from p119_final_t1550/06-yosys-synthesis at CLOCK_PERIOD 15.5; 15.5 in all 29 s2b step configs | ledger_b33b.txt:113-117; ledger_b33.txt:32 |
| C17 | DONE | only the vclk_host source latency (0.9155 early, 3.2996 late); clk propagated (final SDC line 12) | ledger_b33.txt:179-187 |
| E2 | DONE | 0 unknown, unrecognized or deprecated in flow.log, warning.log, error.log | ledger_b33.txt:355-359 |
| G4 | DONE | 1 nonzero timing_violations row of 635: result.csv line 104, max_ss at 14.0 ns, the negative control, 3,512 violations | ledger_b33b.txt:163-164; ledger_b33.txt:379-383 |
| R1 | DONE | 24,075 nets, all routed, 0 diagonal segments; antenna violating nets and pins 0 | place_route_checks_s2b_2026-12-01/README.md:7; ledger_b33.txt:348-351 |
| P3 | DONE | all 11 macro origins are multiples of 5 DBU (grid 0.005 um at 1000 DBU per um), as are all 176,836 placed origins (0 off the grid); x is on the 460 DBU site grid; y sits 2,530 DBU off the 2,720 DBU row pitch for all 11, which is normal for macros | ledger_b33c.txt:3-17; ledger_b33.txt:319-330 |
| P7, V5 | DISCLOSE | the SRAM LEF has 0 ANTENNA lines, so antenna 0 does not cover nets that end at SRAM input pins | ledger_b33.txt:343-346 |
| P19 | DISCLOSE | die 2084.08 x 2058.56 um = 4530.61 sites x 756.82 rows; on the 5 DBU grid | ledger_b33.txt:303-317 |
| D12 | DISCLOSE | VDD and VSS pins, routed, carry the SRAM vccd1 and vssd1 pins through * connections; the final DEF also declares empty special nets vccd1 and vssd1 (0 connections, no wires) | ledger_b33b.txt:166-180; ledger_b33.txt:331, 335-341 |
| PL9 | DONE | 176,836 components, 0 unplaced | ledger_b33.txt:318 |
| K-11 | DISCLOSE | no NONDEFAULTRULES section, 0 nets with an NDR, no NDR key in the config | ledger_b33.txt:4-32, 333 |
| K-12 | DONE | clock nets driven by 33 clkbuf_16 and 266 clkbuf_8; root buffer clkbuf_16 | ledger_b33.txt:20, 282-284 |
| S10 | DONE | LEF 90 pins, DEF 90 (88 SIGNAL, 1 POWER, 1 GROUND), netlist 88 port bits | ledger_b33.txt:257, 332, 337 |
| STA-NL | RECORDED | the post-route STA step 11-openroad-stapostpnr reads 08-openroad-fillinsertion/mnist_cnn_top.nl.v (named in 9 of 9 sta.log files); that file and final/nl/mnist_cnn_top.nl.v have the same sha256 (23871c2910780f15058c5d05a90b85a28aa390988094d942f6be66d46908db25) and 261,882 lines each, so signoff STA timed the final netlist. The s2b run folder holds 29 steps, 01-odb-removeroutingobstructions to 29-misc-reportmanufacturability (ledger_b33c.txt:24); state_in.json of step 11 points STA at the step 08 netlist | ledger_b33c.txt:19-24 |

## Notes

- Observed: CTS_CLK_BUFFERS lists clkbuf_4 (ledger_b33.txt:13), but clock nets are driven only by clkbuf_16 and clkbuf_8 (ledger_b33.txt:282-284); clkbuf_4 instances in the final netlist: 749 (ledger_b33c.txt:25).
- Lines that call ~/s_231/b33_nl.py, b33_def.py and b33_rj.py show the output of those helper scripts; the scripts are not in this folder.
- C11: the first diff in ledger_b33.txt (lines 202 to 253) compares the OpenLane base.sdc with the PnR SDC; the PnR against signoff diff is in ledger_b33b.txt.

## Files

- ledger_b33.txt, ledger_b33b.txt, ledger_b33c.txt: copies of ~/s_231, unchanged.
- MANIFEST.sha256: sha256 of every other file in this folder.
