# Results

Signed-off design: p63_19ns_eco, clock 19 ns (52.6 MHz), signed off on 2026-10-08. Every number on this page comes
from a tracked evidence folder named in its section. The previous version of this page (2026-09-26, 30 ns) is in git
history: git show 5c03d27:docs/RESULTS.md.

## Design

INT8 CNN: conv 3x3x1x8, max pool, conv 3x3x8x16, max pool, FC 400x32, FC 32x10, argmax. 14,344 weights. Five MAC
units, AXI4-Lite, one clock at 19 ns, eleven sky130_sram_1kbyte_1rw1r_8x1024_8 macros: eight feature banks, the image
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
| Unconstrained endpoints | 9 corners | 44, all driven by tie cells (LIM-14) |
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

| | strike 1 | strike 2 | strike 2b (signed off) |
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
| RTL f0d3e00 (cocotb, Icarus) | 500 | 497 (99.40 %) | 500 of 500 |
| Gate level p63_19ns_eco, zero delay | 500 | 497 (99.40 %) | 500 of 500 |
| Gate level p63_19ns_eco, SDF at max_ss and min_ff | 4 (0, 340, 449, 460) | - | 4 of 4 at both corners, 0 X reads, 0 timing-check violations |

The three misses on the first 500 images (340, 449, 460) are errors of the quantized model, reproduced exactly by the
RTL and the netlist. A timing canary (max_ss SDF at 12 ns) gives 6510 timing violations, so the checks fire
(docs/evidence/sdf_gls_cvc_19ns_2026-10-09). The SDF runs do not annotate the SRAM macros (behavioural model) or the
dfstp_1 recovery and removal checks. FP32 accuracy was not measured on the current weights.

## Equivalence (docs/evidence/netlist_equiv_19ns_2026-10-09)

Synthesis netlist against the signed-off netlist, cut at the same 2,715 flops and 11 SRAMs: ABC UNSATISFIABLE in
0.01 s, equivalent. A canary with one gate changed is SATISFIABLE.

## Power and energy (docs/evidence/power_activity_19ns_2026-10-08)

Activity-based, nom_tt, from a gate-level simulation of image 0: 33.20 mW average, 217.2 uJ per inference over
344,327 clocks (6.542 ms, start to done). With the host transfer before start (6.662 ms) about 221 uJ per image.
The 11 SRAM macros draw 21.953 mW (66.1 %) in every phase; flip-flop clock pins and the clock tree add 31.2 %; logic
switching is 0.35 to 0.99 mW. There is no clock gating in this design.

## IR drop and EM (docs/evidence/ir_em_19ns_2026-10-08)

Static IR at ff 1.95 V: worst 1.34 mV with edge-fed sources (VSS, default activity), 0.236 mV with sources on the met5
straps. EM: met4 wire 3.29 % of the tech LEF limit; via4 23.74 % assuming one cut.

## Macro nets (docs/evidence/macro_19ns_2026-10-09)

The adopted floorplan cut routed length on the macros' signal nets from 88,777 to 61,149 um (-31.1 %) against the
2026-09-30 signoff database. At 19 ns: worst setup from an SRAM 3.468 ns (max_ss), worst hold into an SRAM 0.112 ns
(min_ff, TT SRAM library).

## Limits

- SRAM timing at the SS and FF corners comes from scaled estimate libraries, not characterization (LIM-01).
- All 220 SRAM address pins are above the vendor 0.04 ns slew table; the STA tables are flat across slew (W-SLEW).
- The input delay is a fixed 6.0 ns written for 30 ns (31.6 % of 19 ns) (docs/evidence/sdc_19ns_2026-10-08).
- Gate-level timing simulation covers 4 images; the SRAM model has no timing checks.
