# Ledger checks on the s2b record, 30 November

Read-only checks for the issue-list rows below against p119_final_t1550_s2b, its flow run p119_final_t1550, the RTL and the GLS set-up. ledger_b2.txt to ledger_b17.txt and lint_b16_full.txt are the check outputs as they were run (paths in them are as on the machine). IDs written with a hyphen (K-11) pass the repository text check; ledger_b13.txt has that one-character change and no other. lint_with_waivers.txt is the output of lint/run_lint.sh with lint/verilator_waivers.vlt from this commit.

Rows from b2 to b6 record what the file shows; their status is set when the issue list is updated.

| ID | status | evidence file | result |
|---|---|---|---|
| Y10 | RECORDED | ledger_b2.txt | Yosys found 6 FSM state registers (pool_total, u_conv.num_channels_r, u_conv.state, u_fc.state, u_fsm.state, u_fsm.sub) and recoded all 6 to one-hot, with 2, 3, 9, 5, 10 and 4 state bits; 5 other registers were not marked as FSMs |
| Y1 | RECORDED | ledger_b2.txt | "Found and reported 0 problems", 3 times |
| Y4 | RECORDED | ledger_b2.txt | the SETUNDEF pass (undef values to defined constants) runs as synthesis step 195 |
| Y5 | RECORDED | ledger_b2.txt | cell types listed: sky130_ef_sc_hd__decap_12 and sky130_sram_1kbyte_1rw1r_8x1024_8 |
| Y6 | RECORDED | ledger_b2.txt | 0 "Resizing cell port" lines (pattern from the issue list; the file records the count only, line 44) |
| K2 | RECORDED | ledger_b2.txt | 0 CTS "no sinks" warnings (pattern from the issue list; the file records the count only, line 45) |
| P2 | RECORDED | ledger_b3.txt | 11 macros placed + FIXED in the final DEF |
| P3, P19 | RECORDED | ledger_b3.txt | die 2084.08 x 2058.56 um; all 11 macro origins on the 0.005 um manufacturing grid (remainder 0) |
| D12, S10 | RECORDED | ledger_b3.txt | final DEF and LEF: 90 pins, 1 power, 1 ground, 88 signal |
| G13 | RECORDED | ledger_b3.txt | 61,558 INTERCONNECT entries in the final max_ss SDF |
| X5 | OPEN | ledger_b3.txt | RCX_RULESETS in the resolved config maps corner patterns to rule files; its 'nom_*' entry points into the volare 0fe599b2 PDK (line 89). The listing cuts the line, so the min and max entries are not shown |
| E5 | RECORDED | ledger_b3.txt | PDK_ROOT in the resolved config is volare 0fe599b2afb6708d281543108caf8310912f54af (line 78); the same hash appears in README.md, THIRD_PARTY.md, docs/TOOLS.md, docs/REPRODUCE.md and other docs (line 96) |
| E6 | RECORDED | ledger_b3.txt | 15 ERROR_ON flags in the resolved config: 13 True, ERROR_ON_LINTER_WARNINGS and ERROR_ON_LONG_WIRE False; LINTER_ERROR_ON_LATCH True (lines 46 to 60 and 74) |
| PL1 | RECORDED | ledger_b3.txt | resolved config: repair buffers on input and output ports, max cap and max slew margins 20 %, max wire length 1000, remove buffers off |
| X2 | RECORDED | ledger_b4.txt, ledger_b5.txt | 0 SPEF warning lines in the 18 step-11 STA logs |
| PL6 | RECORDED | ledger_b5.txt | global placement ran -timing_driven (GPL-0101, worst slack 5.1e-09) |
| G5 | DONE | ledger_b4.txt, ledger_b6.txt to ledger_b9.txt | the GLS SDF is final/sdf with 22 escaped instance names rewritten (504 references per SDF), byte-identical to final/sdf after map.tsv; max_ss aad571bccae03e82, min_ff 54838c36e977d756 |
| G14 | DONE | ledger_b4.txt to ledger_b6.txt, ledger_b9.txt to ledger_b12.txt | CVC 7.00b defaults to the typ field (cvc.c:2765); typ is below max on 43,596 of 258,886 max_ss triplets (up to 77 ps) and above min on 35,318 of 258,883 min_ff triplets (up to 14 ps); confirmation runs at max_ss with +maxdelays and max_ff with +mindelays, images 1 and 100: all MATCH, 0 X reads, 0 timing violations, no WARN 662 |
| G1 | DISCLOSED | ../gls_cvc_crash_img180_2026-11-29/sdf_errors_by_type.txt | 2,340 SDF annotation errors: 2,332 on the SRAM model (no specify block), 8 recovery and removal entries on dfstp_1 and dfstp_2 (4 each) |
| G2 | DISCLOSED | grep of the two SRAM models (0 specify blocks in rtl/sram_models and tb/test_top/sram_quiet.v) | SRAM timing is covered by STA only |
| G4 | mechanism recorded; per-run results with the GLS sweep evidence commit | ledger_b10.txt | the per-image runner flags any result other than MATCH and any timing violation; the 15.5 ns result rows are committed with the sweep |
| G12 | DONE | ledger_b13.txt | the testbench drives inputs #TIN after the rising edge and samples outputs at T - TS |
| L4 | DONE today, fix next revision | ledger_b13.txt, lint_b16_full.txt | 0 IMPLICIT in lint; none of the 13 RTL files has default_nettype none |
| L1, L2, L5, L6, L13, L15, L20 | DONE | lint_b16_full.txt | all 15 warnings under verilator 5.048 -Wall are in the SRAM simulation model; 0 on the 12 synthesizable RTL files |
| L10 | DONE | lint_with_waivers.txt, lint/verilator_waivers.vlt | 4 waivers, each limited to the SRAM simulation model with its reason; lint rc 0 with waivers |
| L18, G7 | DISCLOSE | ledger_b13.txt | the X-mask in the image, feature and weight buffer wrappers ((^raw_data) === 1'bx) is simulation-only and synthesizes to a capture flop; LATCH 0 in lint (lint_b16_full.txt); RTL to synthesis equivalence in equivalence_s2b_2026-10-29 and the case-split folders of 2026-11-22 and 2026-11-24; not yet explained in docs |
| P4 | DONE | ledger_b13.txt, ledger_b8.txt | SRAM LEF, GDS, lib (TT) and SPICE from volare 0fe599b2 libs.ref; the Verilog views are rtl/sram_models and tb/test_top/sram_quiet.v for GLS |
| P7, V5 | DISCLOSED | ledger_b13.txt, ledger_b14.txt | the SRAM LEF has no ANTENNA data; 374 SRAM input pins on 11 macros (350 nets) are outside the antenna check |
| P12 | DONE | ledger_b14.txt | 10 um halo, reason in DECISIONS.md lines 832 to 838 |
| K-11 | DISCLOSED | ledger_b13.txt | no clock NDR or shielding in the config |
| R6 | DONE | ledger_b15.txt, ledger_b16.txt | parent run detailed routing: pin access start and complete only; 10 DRT-0349 (mcon LEF58_ENCLOSURE skipped, covered by signoff DRC 0) |
| X6 | DONE | ledger_b13.txt | nom SPEF: 480,958 coupling caps, 131,213 to ground |
| E9 | DONE for the s2b folder | ledger_b13.txt | 29 steps, all with state_out.json |
| note | RECORDED | ledger_b14.txt, grep of rtl/ | 12 of 13 RTL files declare no timescale; lint sets it with --timescale |
