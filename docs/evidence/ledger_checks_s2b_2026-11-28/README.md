# Ledger checks on the s2b layout of record

Read-only checks for 20 ledger rows against p119_final_t1550_s2b (final netlist 23871c2910780f15) and its flow run p119_final_t1550, the RTL in rtl/ and the SDCs in syn/. Nothing was rerun.

held_t1.txt is the output of the first pass (grep and netlist checks for all 20 rows). ledger_checks.sh is the second pass; its output is checks_out.txt, and it writes x1_drivers.tsv. Home paths in both outputs are shown as ~.

| ID | check | command | result | status |
|---|---|---|---|---|
| L3 | `>>` used where `>>>` is needed | grep `>>` and `>>>` in rtl/; declaration of the shifted operand | 4 hits of `>>>`, 3 in comments; fsm_controller.v:192 `product >>> 23` with `reg signed [63:0] product` (line 183). No plain `>>` in rtl/ | done |
| L9 | clock used as data or inverted in RTL | grep `~clk`, logical not of clk, clk in logic; `.clk0`/`.clk1` connections | no clk in any logic expression; all 6 SRAM clock ports are wired to clk (feature_buffer.v 57/66, image_buffer.v 39/48, weight_buffer.v 52/61) | done |
| L12 | initial blocks in synthesizable RTL | grep -w initial rtl/ | one, bias_rom.v:21: four `$readmemh` calls that fill the 66-entry bias ROM, read with `always @(*)` | done |
| L17 | both clock edges in one module | grep negedge rtl/ | negedge only in the vendor SRAM model (sky130_sram_1kbyte_1rw1r_8x1024_8.v lines 110, 120, 128), none in design RTL | done |
| C1 | object not found in a constraint | grep "not found" in 44 STA logs of both runs | 18 logs have hits, all "module not found" for fill, decap and tap cells in the fill-step netlist; other messages 0 | done |
| C4 | inverted SRAM clock handled wrongly | netlist: each SRAM clk0/clk1 pin traced back through its drivers | all 22 pins reach clk through 6 or 7 clkbuf_8/clkbuf_16 cells with 0 inverters; the falling-edge write and read happen inside the macro | done |
| C5 | SRAM clock defined as its own clock | create_clock / create_generated_clock in the 3 SDCs | clk 15.5 ns on the clk port and virtual vclk_host 15.5 ns; no generated clock | done |
| C6 | asynchronous clock groups by mistake | grep set_clock_groups | 0 | done |
| C7 | broad false or multicycle paths | every set_false_path, set_multicycle_path, set_max_delay, set_min_delay, set_disable_timing, set_case_analysis | one in each SDC: `set_false_path -from [get_ports rst]` (final SDC lines 190-191) | done |
| C11 | different SDC at different stages | diff signoff vs PnR SDC; command counts PnR vs final | non-comment differences: set_max_transition 0.75 vs 0.6 and set_max_fanout 16 vs 10, as docs/CONSTRAINTS.md states; final SDC has the same commands written out per port | done |
| C13 | clock uncertainty zero or unrealistic | set_clock_uncertainty in the 3 SDCs | setup 0.5 ns, hold 0.25 ns in all three | done |
| C14 | unsupported SDC command ignored | grep unsupported, unknown command, ignored in STA logs | only ORD-0039 ".openroad ignored with -python", 18 times | done |
| C15 | synthesis period differs from signoff | create_clock periods; CLOCK_PERIOD in config and resolved.json | 15.5 ns in all 3 SDCs, config_final_t1550.json and resolved.json | done |
| C17 | pre-CTS latency left after CTS | set_clock_latency and set_propagated_clock | latency only as -source on virtual vclk_host (0.9155 / 3.2996 ns); clk propagated in the final SDC | done |
| K3 | inverter position in the clock tree | as C4 | 0 inverters on any SRAM clock path | done |
| R1 | open or partly routed nets with DRC 0 | final DEF: nets with 2 or more connections and no routing; final metrics | 24,075 nets, 0 unrouted; route DRC 0, antenna 0, 0 critical disconnected pins | done |
| E2 | mistyped config variable ignored | grep unknown, unused, deprecated, ignored in run logs | none; the only matches are the VSRC_LOC_FILES note (8) and a PSM note (2) | done |
| X1 | nets without parasitics in STA | the 243 unannotated drivers of checks.rpt (min_ff), by cell, and whether the pin is on any net of the final DEF | 243 = clkbuf_4 54, conb_1 44, SRAM dout0 88, clkbuf_8 10, inverter types 47 (clkbuf_4 + clkbuf_8 + inverters = 111, the CTS dummy loads of the clock-tree figure; conb_1 44 are tie-cell outputs with no load, 33 HI and 11 LO; the 88 are the unused port-0 read outputs); 0 pins on a DEF net, so nothing to annotate (x1_drivers.tsv) | done |
| L19 | undriven outputs | the 88 disconnected pins of step 04 by pin | 88 entries, all starting with "do" (8 printed in full as dout0, the rest cut off by the table); dout0 is left open in the RTL of all 3 buffers ("port 0 is write-only"), 8 pins on each of 11 SRAMs | done |
| S4 | unconnected macro pins | as L19 | 88 dout0 pins, 0 critical, power pins connected | done |

Not covered: the final SDC's per-port input and output delays were not compared value by value with the PnR SDC.
