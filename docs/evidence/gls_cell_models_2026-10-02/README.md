# Gate-level simulation cell models: wording correction (2026-10-02)

gls_subset48_eco2_2026-10-01/README.md and the ledger row citing 8eb4d80 describe the gate-level
runs as "zero delay". tb/test_top/Makefile.gls compiles the cell models with -DFUNCTIONAL
-DUNIT_DELAY=#1, and both gate-level runs (the 48-image subset and the one-image run in
gls_1img_eco2_2026-09-30) were built with it. In sky130_fd_sc_hd.v (open_pdks 0fe599b2)
UNIT_DELAY appears 116 times, all on sequential primitives (90 udp_dff, 26 udp_dlatch), and the
file's timescale is 1 ns / 1 ps (unit_delay_lines.txt).

So the runs used functional cell models with combinational cells at zero delay and flip-flop
and latch outputs changing 1 ns after their clock or enable edge, against a 10 ns testbench
clock, with no SDF. The results do not change: 48 of 48 images equal to RTL, and the SRAM read
traces equal to RTL. Read "zero delay" in those files as "functional models, unit-delay
sequential cells, no SDF".
