# Results

Layout of record: p119_final_t1550_s2b, clock 15.5 ns (64.5 MHz), built from the RTL with the AXI fix. Every number on this page comes from the evidence folder named in its section, under docs/evidence. The page for the earlier 19 ns layout p63_19ns_eco is docs/RESULTS_19ns_p63.md.

## Design

INT8 CNN: conv 3x3x1x8, max pool, conv 3x3x8x16, max pool, FC 400x32, FC 32x10, argmax; 14,344 weights. Five MAC units, an AXI4-Lite port (docs/HOST_INTERFACE.md), one clock, eleven sky130_sram_1kbyte_1rw1r_8x1024_8 macros: eight feature banks, the image buffer and two weight banks. Die 2084.08 x 2058.56 um with the macros in a ring, 47,448 standard cells (final/metrics.json). OpenLane 2.3.10, sky130A, open_pdks 0fe599b2.

## Signoff (drc_record_s2b_2026-11-20, sta_est_9corner_s2b_2026-10-30)

| Check | Corner | Result |
|---|---|---|
| Route DRC, KLayout DRC (flow deck), XOR, antenna | - | 0 |
| LVS | - | circuits match uniquely, 24,471 devices and 24,320 nets on each side (lvs_scope_s2b_2026-11-19) |
| Magic DRC from the DEF and from the GDS | - | 0 |
| Full KLayout deck, nothing excluded | - | 79,522 items, all inside OpenRAM cells (drc_klayout_full_s2b_2026-11-19) |
| Setup | 9 corners | worst +0.7534 ns (max_ss), TNS 0 |
| Hold | 9 corners | worst +0.0643 ns (max_ff), TNS 0 |
| Max cap, max fanout | 9 corners | 0 |
| Min pulse width | 9 corners | 0 violations, worst slack 6.5956 ns (pulse_width_sram_clock_s2b_2026-11-17) |
| Max slew | ss | 220, all SRAM address pins over the vendor 0.04 ns table; worst 0.0689 ns, none over the 0.077 ns target (sram_breakeven_waivers_s2b_2026-11-17, W-SLEW) |
| Static IR | ff 1.95 V | 1.79 mV worst on VDD with edge sources, 1.99 % of 90 mV (ir_em_s2b_2026-10-30) |
| Unconstrained endpoints | 9 corners | 44: 33 tied low, 11 tied high (wmask0 of the 11 SRAMs) |
| Hold-fix cells | - | 2,810 (hold_cells_s2b_2026-11-18) |
| Metal density | - | 0 items on the maximum-density deck; no fill, so minimum density is not checked (density_s2b_2026-11-19) |

## Timing per corner (sta_est_9corner_s2b_2026-10-30, corner_set_s2b_2026-11-20)

The TT corners use the PDK TT SRAM library; the SS and FF corners use the estimate libraries.

| Corner | Worst setup (ns) | Worst hold (ns) |
|---|---|---|
| max_ss_100C_1v60 | 0.7534 | 0.1748 |
| nom_ss_100C_1v60 | 0.9968 | 0.3236 |
| min_ss_100C_1v60 | 0.8889 | 0.4419 |
| max_tt_025C_1v80 | 3.7417 | 0.2639 |
| nom_tt_025C_1v80 | 3.6474 | 0.2793 |
| min_tt_025C_1v80 | 3.5722 | 0.2709 |
| max_ff_n40C_1v95 | 4.4578 | 0.0643 |
| nom_ff_n40C_1v95 | 4.3836 | 0.0705 |
| min_ff_n40C_1v95 | 4.3267 | 0.0649 |
| ss_n40C_1v60, outside the set | -1.0869 | -0.2849 |
| ff_100C_1v95, outside the set | +4.4011 | +0.0862 |

## Clock period (period_sweep_s2b_2026-11-19)

From 15.5 to 13.5 ns, worst setup falls by 1.0000 ns per ns of period at every corner and hold does not move. Period at which worst setup reaches zero:

| Corner | Limiting group | Period, ns |
|---|---|---|
| max_ss_100C_1v60 | reg2reg | 14.7466 |
| min_ss_100C_1v60 | in2reg | 14.6111 |
| nom_ss_100C_1v60 | in2reg | 14.5032 |
| max_tt_025C_1v80 | in2reg | 11.7583 |
| min_tt_025C_1v80 | in2reg | 11.9278 |
| nom_tt_025C_1v80 | in2reg | 11.8526 |
| max_ff_n40C_1v95 | in2reg | 11.0422 |
| min_ff_n40C_1v95 | in2reg | 11.1733 |
| nom_ff_n40C_1v95 | in2reg | 11.1164 |

Values below 13.5 ns are extrapolated and assume the same path stays worst in its group.

## Function

| Model | Images | Correct vs label | Digit equals INT8 golden |
|---|---|---|---|
| INT8 golden model (accuracy_fp32_10k_2026-10-28) | 10,000 | 9,903 (99.03 %) | reference |
| RTL of record, Verilator and cocotb (rtl_regression_sharded_2026-11-20) | 500 | 497 | 500 of 500 |
| s2b final netlist, SDF at max_ss and min_ff (gls_sdf_s2b_2026-11-03) | 4 (0, 340, 449, 460) | - | 4 of 4 at both corners, 0 X reads, 0 timing violations |

The three label misses (340, 449, 460) are errors of the INT8 model. With a 12 ns clock the SDF set-up gives 71,046 timing violations, so the checks can fail.

## Equivalence (equivalence_s2b_2026-10-29)

Synthesis netlist against the final s2b netlist, cut at the flops: the miter is UNSATISFIABLE, and a canary with one gate changed is not. RTL against the synthesis netlist: 6,074 of 6,092 checks proven, 18 timed out, none SAT.

## Power and energy (activity_power_s2b_2026-11-18, activity_power_corners_s2b_2026-11-18)

From the SDF simulation of image 0, five activity windows weighted by their phase clocks. 347,627 clocks start to done, 5.3882 ms.

| Corner | Average mW | Energy uJ per inference |
|---|---|---|
| SS | 38.378 | 206.79 |
| TT (nom_tt) | 41.159 | 221.77 |
| FF | 43.209 | 232.82 |

The 11 SRAMs take 26.862 mW in every window; in the conv1 window that is 64.8 % (power_breakdown_s2b_2026-11-18). The vectorless total on the same inputs is 48.6888 mW. There is no clock gating.

## IR drop and EM (ir_em_s2b_2026-10-30, em_limits_s2b_2026-11-19, ir_layout_compare_s2b_2026-11-21)

Static at ff 1.95 V, default activity: 1.79 mV on VDD and 1.73 mV on VSS with edge sources, 0.284 and 0.320 mV with sources on the straps. EM against the tech LEF limits: via4 with one cut at 46.3 %, met4 wire 8.7 %, met1 rail 8.4 %.

## Limits

- SRAM timing at the SS and FF corners comes from estimate libraries (the TT library times 1.93 and 0.62), not characterization.
- ss_n40C_1v60 is outside the 9-corner set and fails setup by 1.0869 ns at 15.5 ns.
- 220 SRAM address pins are over the vendor 0.04 ns slew table at the ss corners (W-SLEW).
- No crosstalk analysis. Scaling all coupling capacitance by 2 gives setup -0.7838 ns at max_ss (si_coupling_s2b_2026-11-19).
- Gate-level timing simulation covers 4 images.
- RTL to synthesis equivalence leaves 18 checks unproven.
- 2,810 hold-fix cells.
- No DFT, no clock gating, no metal fill.
