# Results

History page. The layout of record is p119_final_t1550_s2b at 15.5 ns, in docs/RESULTS.md. This 19 ns layout has the AXI slave from before DEC-13, which hangs a host that sends address and data in different cycles; its numbers are the earlier signoff and are kept as history.

Signed-off design: p63_19ns_eco, clock 19 ns (52.6 MHz), signed off on 2026-10-08. Every number on this page comes
from a tracked evidence folder named in its section. The previous version of this page (2026-09-26, 30 ns) is in git
history: git show 5c03d27:docs/RESULTS.md.

The layout was signed off on the RTL before the AXI fix (commit d06d506). That fix makes the slave accept
the address and the data in separate cycles, hold a write until the previous response is taken, and refuse a new read
while one is pending. It passes 4 new split-channel tests and all 50 MNIST images in RTL simulation, and synthesizes to
2,753 flip-flops (+38) and 196,651 um2 (+0.58 %). It has not been through place and route; until the next signoff,
every layout number on this page is for the RTL in tag signoff-19ns-2026-10-15 (2,715 flip-flops).

## Design

INT8 CNN: conv 3x3x1x8, max pool, conv 3x3x8x16, max pool, FC 400x32, FC 32x10, argmax. 14,344 weights. Five MAC
units, an AXI4-Lite CSR port, one clock at 19 ns, eleven sky130_sram_1kbyte_1rw1r_8x1024_8 macros: eight feature banks, the image
buffer and two weight banks. The host streams all 14,344 weight bytes per image over AXI (3,586 32-bit writes at
address 0x4) into the two weight banks, used as one 2,048-byte circular window (DECISIONS.md DEC-02). OpenLane 2.3.10,
sky130A, open_pdks 0fe599b2.

## Signoff (docs/evidence/signoff_audit_2026-10-13)

| Check | Corner | Result |
|---|---|---|
| KLayout DRC, XOR, antenna, route DRC | - | 0 |
| LVS | - | circuits match uniquely, 24,367 devices and 24,265 nets on both sides |
| Hybrid Magic DRC | - | 0 |
| Setup | 9 corners | worst +2.9342 ns (max_ss), TNS 0 |
| Hold | 9 corners | worst +0.0458 ns (max_ff, SRAM SS/FF estimate libraries); +0.0555 ns with the TT SRAM library (flow STA) |
| Max cap, max fanout, min pulse width | 9 corners | 0 violators |
| Max slew | ss | 220 rows, all SRAM address pins, worst 0.0739 ns: above the vendor 0.04 ns table, below the 0.077 ns project target (D-060, W-SLEW) |
| Static IR | ff 1.95 V | 1.338 mV worst on VSS, 1.49 % of the 90 mV budget (W-IR) |
| Unconstrained endpoints | 9 corners | 44, all driven by tie cells |
| Hold-fix cells | - | 3,195 in the final netlist; the flow metric hold_buffer (771) counts only the global-route pass |
| Metal density | - | 0 violations of the maximum-density deck (W-DENSITY) |

## Clock period (docs/evidence/period_sweep_2026-10-08)

| Period | Verdict | Worst setup | Worst hold | Limiting path |
|---|---|---|---|---|
| 18 ns | PASS | +0.946 max_ss | +0.115 max_ff | input s_wvalid |
| 19 ns | PASS | +2.987 max_ss | +0.097 max_ff | input s_awvalid |
| 20 ns | PASS | +4.134 min_ss | +0.117 min_ff | SRAM g_sram[4] dout1 (half-cycle read) |

Numbers before the post-route ECO. Input paths are the worst setup group at 18 and 19 ns: they carry the fixed 6.0 ns
SDC input delay and hold-fixing delay cells, so their slack does not scale with the period. Register to register alone
would allow about 15.4 to 15.9 ns, a first-order figure on the same placed cells, not a signed-off period. 19 ns was
chosen because the post-route ECO was closed there.

## Post-route ECO (docs/evidence/eco_19ns_2026-10-08)

| | attempt 1 | attempt 2 | attempt 3 (signed off) |
|---|---|---|---|
| address pins above 0.077 ns | 63 of 220, worst 0.119693 | 5 of 220, worst 0.078527 | 0 of 220, worst 0.073899 |
| setup, worst (max_ss) | +2.906 | +2.950 | +2.934 |
| hold, worst (max_ff, estimate libraries) | +0.0379 | +0.0403 | +0.0458 |
| half-cycle read slack (max_ss) | +3.389 | +3.121 | +3.085 |

This was not a local ECO: legalization moved about 12,600 placed instances and every net was re-routed. The full
signoff above covers the result.

## Function (docs/evidence/accuracy_table_19ns_2026-10-12)

| Model | Images | Correct vs label | Digit equals INT8 golden |
|---|---|---|---|
| INT8 golden model (Python, bit-exact with the RTL) | 10,000 | 9,903 (99.03 %) | reference |
| RTL 3419679 (cocotb, Icarus) | 500 | 497 (99.40 %) | 500 of 500 |
| RTL with the AXI fix d06d506 (cocotb, Verilator; docs/evidence/regression_500_2026-10-22.log) | 500 | 497 (99.40 %) | 500 of 500 |
| Gate level p63_19ns_eco, unit delay | 500 | 497 (99.40 %) | 500 of 500 |
| Gate level p63_19ns_eco, SDF at max_ss and min_ff | 4 (0, 340, 449, 460) | - | 4 of 4 at both corners, 0 X reads, 0 timing-check violations |

The three misses on the first 500 images (340, 449, 460) are errors of the quantized model, reproduced exactly by the
RTL and the netlist. A planted timing fault (max_ss SDF at 12 ns) gives 6510 timing violations, so the checks fire
(docs/evidence/sdf_gls_cvc_19ns_2026-10-09). The SDF runs do not annotate the SRAM macros (behavioural model) or the
dfstp_1 recovery and removal checks. FP32 on the current weights is 99.03 %, the same as INT8
(docs/evidence/accuracy_fp32_10k_2026-10-28).

## Equivalence (docs/evidence/netlist_equiv_19ns_2026-10-09)

Synthesis netlist against the signed-off netlist, cut at the same 2,715 flops and 11 SRAMs: ABC UNSATISFIABLE in
0.01 s, equivalent. A planted one-gate change is SATISFIABLE, so the check can fail.

## Power and energy (docs/evidence/power_activity_19ns_2026-10-08)

Activity-based, nom_tt, from a unit-delay gate-level simulation of image 0 (REF-06): 33.20 mW average, 217.2 uJ per inference over
344,327 clocks (6.542 ms, start to done). With the host transfer before start (6.662 ms) about 221 uJ per image.
The 11 SRAM macros draw 21.953 mW (66.1 %) in every phase; flip-flop clock pins and the clock tree add 31.2 %; logic
switching is 0.35 to 0.99 mW. There is no clock gating in this design. The flow metric power__total (36.6 mW) is the
vectorless figure at the FF corner and is not used here.

## IR drop and EM (docs/evidence/ir_em_19ns_2026-10-08)

Static IR at ff 1.95 V: worst 1.34 mV with edge-fed sources (VSS, default activity), 0.236 mV with sources on the met5
straps. EM: met4 wire 3.29 % of the tech LEF limit; via4 23.74 % assuming one cut. The flow metric ir__drop__worst
(0.255 mV) uses the flow's default source model and is not used here.

## Macro nets (docs/evidence/macro_19ns_2026-10-09)

The adopted floorplan cut routed length on the macros' signal nets from 88,777 to 61,149 um (-31.1 %) against the
2026-09-30 signoff database. At 19 ns: worst setup from an SRAM 3.468 ns (max_ss), worst hold into an SRAM 0.112 ns
(min_ff, TT SRAM library).

## Limits

- The layout has the AXI slave from before the fix (see the top of this page).
- SRAM timing at the SS and FF corners comes from scaled estimate libraries, not characterization.
- All 220 SRAM address pins are above the vendor 0.04 ns slew table; the STA tables are flat across slew (W-SLEW).
- The input delay is a fixed 6.0 ns written for 30 ns (31.6 % of 19 ns) (docs/evidence/sdc_19ns_2026-10-08).
- Gate-level timing simulation covers 4 images; the SRAM model has no timing checks.
- The gate-level runs labelled zero-delay in gls500_19ns_2026-10-12, accuracy_table_19ns_2026-10-12 and
  power_activity_19ns_2026-10-08 used unit-delay cell models (tb/test_top/Makefile.gls line 7; ledger row 2026-10-21).
- 3,195 hold-fix cells, 13.0 % of the 24,562 placed logic cells, from stacked hold margins.
- Standard cells use 12.8 % of the core area outside the macros; the clock pin sits at the die corner.
- No DFT, no clock gating, no SI analysis, no metal fill.
- scripts/reproduce_19ns.sh rebuilds this layout only from tag signoff-19ns-2026-10-15, not from the current RTL.
