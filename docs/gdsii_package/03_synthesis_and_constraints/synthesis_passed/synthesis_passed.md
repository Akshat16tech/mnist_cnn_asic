# Synthesis and constraints, passed: layout of record p119_final_t1550_s2b

Run:      p119_final_t1550 (front end and PnR) and p119_final_t1550_s2b (signoff), 15.5 ns
GDS:      final/gds/mnist_cnn_top.gds, sha256 1fcb24d6a591cd39 (checked in the release archive 311ceaeb)
Netlist:  23871c2910780f15

## Result of record (docs/RESULTS.md at a1b6486)

### Design

INT8 CNN: conv 3x3x1x8, max pool, conv 3x3x8x16, max pool, FC 400x32, FC 32x10, argmax; 14,344 weights. Five MAC units, an AXI4-Lite port (docs/HOST_INTERFACE.md), one clock, eleven sky130_sram_1kbyte_1rw1r_8x1024_8 macros: eight feature banks, the image buffer and two weight banks. Die 2084.08 x 2058.56 um with the macros in a ring, 47,448 standard cells, 22,782 of them taps and 615 diodes (final/metrics.json, docs/evidence/final_layout_p119_t1550_s2b_2026-10-30, docs/evidence/tap_reach_s2b_2026-11-19). OpenLane 2.3.10, sky130A, open_pdks 0fe599b2; the other tool versions are in docs/TOOLS.md.

### Equivalence

Evidence: equivalence_s2b_2026-10-29.

Synthesis netlist against the final s2b netlist, cut at the flops: the miter is UNSATISFIABLE, and a canary with one gate changed is not. RTL against the synthesis netlist: 6,074 of 6,092 checks proven, 18 timed out, none SAT. A case split on the requantizer multiplier constant then proved 12 of the 18 (equiv_casesplit_s2b_2026-11-22), leaving 6: the D inputs of rq_prod_r[28] to [33] at multiplier 27743, each stopped at 3,600 s. A second split, on bits 27 and 28 of rq_x_r with the multiplier fixed at 27743, proved all 6, 24 of 24 sub-cases UNSAT (equiv_casesplit2_1452_s2b_2026-11-24, equiv_casesplit2_1454_1462_s2b_2026-11-24), so 6,092 of 6,092 are proven.

## Fixes adopted on the way

- RTL-to-netlist equivalence: partial by EQY, proved by a register cut (RTL equals synthesis netlist by register cut)

## Open items, stated

- RTL-to-netlist equivalence is not checked inside the flow

## Files

tool.png          real lines from the s2b evidence files listed below, with line numbers
plot_fig_area_blocks_s2b.png figure of record, docs/figures/02_synthesis/01_fig_area_blocks_s2b.png
plot_fig_sdc_s2b.png figure of record, docs/figures/02_synthesis/02_fig_sdc_s2b.png

## Gate level view of one accumulator bit (rendered 2026-12-30)

Netlist:  pnr/openlane/runs/p119_final_t1550_s2b/final/nl/mnist_cnn_top.nl.v, sha256 23871c2910780f15, the final netlist of record
Library:  sky130_fd_sc_hd__tt_025C_1v80.lib, open_pdks 0fe599b2
Tools:    Yosys 0.65+57 (git sha1 9d0cdb855, g++ 11.4.0-1ubuntu1~22.04.3 -fPIC -O3) (read_liberty -lib, read_verilog, show); dot - graphviz version 2.43.0 (0)

The 15 cells that compute u_conv.u_mac_array.u0.s3_acc[7], bit 7 of the accumulator of MAC unit 0:

- half sum: s3_acc[7] and s2_product[7] into nand2 _22353_ and or2 _22354_, combined by nand2 _22355_
- carry from bits 5 and 6: or2 _22336_, and2 _22345_ and o211ai _22346_ into a32o _22356_, with flops _30436_ (s3_acc[6]) and _30480_ (s2_product[6])
- sum: xnor2 _22357_ of the half sum and the carry
- mux2 _22358_ loads s2_bias[7] (flop _30469_) on clear, mux2 _22359_ keeps s3_acc[7] when no product is valid, and and2 _22360_ drives D of flop _30437_, which holds s3_acc[7]

The select lines are buffered: net2242 is s2_clear after clkbuf_16 fanout2246 and buf_4 fanout2242, and net1016 and net1411 come from other buffer trees. Those buffers are not in the 15 cell view; the 31 cell input cone with them, including hold cell hold933 (dlygate4sd3_1) on D of _30469_, is tool_yosys_gate_acc7_cone.svg.

Instances in the final netlist, counted from the file:

| cell type | instances |
|---|---|
| nand2 | 910 |
| nor2 | 499 |
| xor2 | 83 |
| xnor2 | 117 |
| fa (full adder) | 0 |
| ha (half adder) | 0 |
| flip-flops (df*) | 2,753 |

The netlist has no fa or ha cells: synthesis built the adders from XOR, XNOR, NAND, NOR and AND-OR cells.

| file | view | sha256 |
|---|---|---|
| tool_yosys_gate_acc7.png | the 15 cells above, select -set keep, show @keep %x1 | 04b333afc66eef58 |
| tool_yosys_gate_acc7.svg | the same view, scalable | b3b791dfaf91c188 |
| tool_yosys_gate_acc7_cone.svg | input cone of s3_acc[7], 14 steps, clock pins not followed, 31 cells | cd18689a643c0a4e |

Scripts: gate_acc7/draw_path.ys and draw.ys; score.txt lists the cone size and XOR count for every bit of s3_acc.

## Block and gate schematics (rendered 2026-12-31)

Block view: Yosys of the RTL at 3a3fd70, top module mnist_cnn_top, submodules read as port-only boxes, the 154 glue cells of the top left out. Script, log and dot in sims/schem: blocks.ys, blocks.log, blocks_only.dot.

Gate view: rtl/axi/axi_lite_slave.v synthesized alone by Yosys (synth -flatten, dfflibmap and abc with the tt liberty): 394 cells, 101 dfxtp_1, cell area 3519.6 um2 (axi_stat2.txt). Drawn by netlistsvg 1.0.2 from axi.json; the PNG views rendered by rsvg-convert 2.58.0 (raw\render_note.txt). View only; not the netlist of record. Files in schem/axi_netlistsvg: axi_json.ys, axi.json, axi_stat2.txt, axi_gates.svg.

| file | view | sha256 |
|---|---|---|
| tool_yosys_top_blocks.png | the 9 blocks of mnist_cnn_top and their wires, with caption | d9859e26ee648189 |
| tool_yosys_top_blocks.svg | the same drawing, scalable | 0e87952c6757bb88 |
| tool_netlistsvg_axi_gates.png | AXI slave gates, 0.25 scale, with caption | b6c9fad8a85e6144 |
| tool_netlistsvg_axi_gates_zoom.png | AXI slave gates, one window at full scale | b9d6c7c8213a1ede |
| tool_netlistsvg_axi_gates.svg | AXI slave gates, full drawing, scalable | 3f0fca3a1ac828f8 |

## Source

| file | taken from | sha256 |
|---|---|---|
| RESULTS.md | repo at 3a3fd70: docs/RESULTS.md | 3d9163d53e502f6f |
| README.md | repo at 3a3fd70: docs/evidence/eco_equiv_planted_s2b_2026-11-22/README.md | cd46fbb6b46ca401 |
| README.md | repo at 3a3fd70: docs/evidence/equiv_casesplit2_1452_s2b_2026-11-24/README.md | c8867720cc9a4a30 |
| README.md | repo at 3a3fd70: docs/evidence/equiv_casesplit2_1454_1462_s2b_2026-11-24/README.md | 570fd3ac017462d6 |
| README.md | repo at 3a3fd70: docs/evidence/equiv_casesplit_s2b_2026-11-22/README.md | d2a6a86437b1f810 |
| README.md | repo at 3a3fd70: docs/evidence/equivalence_s2b_2026-10-29/README.md | 3df8102e19462505 |
| README.md | repo at 3a3fd70: docs/evidence/resynth_line_shift_s2b_2026-12-16/README.md | 7c950d03e14e4f0d |
| plot_fig_area_blocks_s2b.png | repo at 3a3fd70: docs/figures/02_synthesis/01_fig_area_blocks_s2b.png | e1b7dd44f08138b5 |
| plot_fig_sdc_s2b.png | repo at 3a3fd70: docs/figures/02_synthesis/02_fig_sdc_s2b.png | 0230b181128740cb |
