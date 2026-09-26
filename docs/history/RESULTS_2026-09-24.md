# Results

State of the design on 2026-09-24. Every number points to a tracked file in this repo.
The previous version of this page, as of 2026-09-07, is docs/history/RESULTS_2026-09-07.md.

## Design

INT8 CNN: conv 3x3x1x8, max pool, conv 3x3x8x16, max pool, FC 400x32, FC 32x10, argmax.
14,344 weights. Five MAC units, AXI4-Lite, one 30 ns clock, nine
sky130_sram_1kbyte_1rw1r_8x1024_8 macros (eight feature banks and the image buffer).
OpenLane 2.3.10, sky130A, open_pdks 0fe599b2.

## Function

| Check | Result | Evidence |
|---|---|---|
| RTL vs labels, first 500 test images | 497/500, misses 340, 449, 460 | docs/evidence/regression_500_2026-09-23.log |
| RTL vs the Python INT8 model, same 500 | 500/500 agree | same file |
| INT8 model, all 10,000 test images, current weights | 9,903/10,000 (99.03%) | docs/evidence/accuracy_int8_10k_2026-09-24/summary.txt |
| Gate-level sim of the synthesized netlist, first 10 images | 10/10, same prediction and same simulation time as RTL (image 0 ends at 3,351,590 ns) | docs/evidence/gls_2d81b63/gls_10img_results.txt |

The three RTL misses are misclassifications by the quantized model itself; the RTL
matches the model image for image.

The FP32 model scored 99.03% on 2026-07-27, with the weights that commit 0ae198d
replaced on 2026-08-05 (docs/history/accuracy_report_2026-07-27.txt). It is not
comparable to the INT8 figure above and has not been re-measured, because the only
script that computes it, model/quantize.py, also rewrites the weight files (its lines 224 to 258).

## Synthesis

Run p18_synth_2d81b63, netlist sha256 cb9a875a..., 30,056 cells, 320,835 um2
(docs/evidence/synth_2d81b63/summary.txt).

Eight memories are built from logic (listed in docs/evidence/synth_2d81b63/summary.txt). Six are small register files that are meant to
be flops (conv act_bank, conv wbank_0 to wbank_3, fsm fc2_buf). Two are ROMs: the
14,344-byte weight ROM and the bias ROM. Synthesized on their own (Yosys synth and
ABC to sky130_fd_sc_hd TT, an estimate, not OpenLane's script), the weight ROM is
9,510 cells and 56,803 um2, about 32% of the design's cells and 18% of its area; the
bias ROM is 159 cells and 893 um2
(docs/evidence/rom_standalone_2026-09-24/summary.txt). Moving the weights into SRAM is the next change,
and these are its before-numbers. Whether the ROM's wiring is what stops routing
is a hypothesis that change will test.

Timing at TT, all pre-placement with no wire RC, so none of these are closure numbers:
setup WNS -14.57 ns with high-fanout nets not yet buffered; +13.27 ns after
repair_design on the unplaced netlist; hold WNS +0.096 ns (-14.57 and hold from
docs/evidence/synth_2d81b63/summary.txt, +13.27 from docs/evidence/fsm_encoding_ab_2026-09-23.txt).

Yosys re-encodes six FSMs to one-hot. Pinning them to binary cost 601 cells (+2.0%)
and 2.15 ns of post-repair slack in an A/B, so the pin was reverted (docs/evidence/fsm_encoding_ab_2026-09-23.txt).

## Equivalence, RTL vs netlist

129 partitions, all attempted with sat: 75 proved, 53 unknown, 1 stopped at the
memory limit, 0 not equivalent (docs/evidence/eqy_2d81b63/summary.txt). The 54 unproven partitions remain unproven: only 78
names match between RTL and netlist, because the netlist writes each register bit as
its own wire, and sby with z3 needs more than this machine's 5.9 GB on them (docs/evidence/eqy_2d81b63/summary.txt).

## Not done yet

The nine-macro design has never finished detailed routing; FINDINGS.md has the
measurements from the last attempt. The current RTL synthesizes to netlist cb9a875a
(docs/evidence/netlist_pin_pool_done_sig_2026-09-25.txt), and that netlist has been
placed once: run fp_base_707e3eb went through clock tree synthesis and stopped in
global routing with GRT-0118 (forensics/ledger.csv, stop_step OpenROAD.GlobalRouting).
After post-CTS repair, at nom_tt_025C_1v80 with estimated wire RC, setup worst slack
is 11.32 ns and hold worst slack 0.062 ns; std-cell utilization is 14.3% of the core
outside the macros, or 48.6% of the core counting the nine macros (same ledger row).
A 5-iteration global-route probe of that placement leaves 35,759 overflow, 19,265 of
it on met2 (docs/evidence/grt_probe_fp_base_2026-09-25). Because that run stopped
before detailed routing, the current RTL has no routed design and so no DRC, LVS,
SPEF, signoff STA, IR drop or GDS. All timing is TT only: the SRAM macro ships a single
TT Liberty file (the one lib entry under MACROS in pnr/openlane/config.json), and
STA_CORNERS lists only tt_025C_1v80 corners (same ledger row).

DECISIONS.md records decisions and retractions, FINDINGS.md the routing-failure
analysis, and HARNESS.md how the tests run.
