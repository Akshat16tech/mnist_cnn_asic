# Lint fix with the signed-off netlist unchanged, 2026-10-15

## Before

The flow's Verilator lint reported 443 warnings on the signed-off RTL (CI run, docs/evidence/ci_synth_proof_2026-10-14):

- 442 TIMESCALEMOD on OpenLane's generated blackbox stubs: 441 on the standard-cell stub file, 1 on the SRAM stub. Cause: 12 RTL files start with `` `timescale 1ns/1ps `` and the stubs have none.
- 1 UNUSEDSIGNAL: rtl/control/fsm_controller.v line 230, rq_prod_r[22:0]. These bits are never read: the requantization keeps rq_prod_r[54:23], a shift right by 23. The synthesized netlist already had no logic for them.

README.md (LIM-10) said "all 442 are on OpenLane's SRAM stubs". Both the count and the location were wrong.

## Change

lint_fix_keep.patch: in the 12 RTL files the timescale line is replaced in place by a one-line comment, and the rq_prod_r declaration carries a verilator lint_off / lint_on UNUSEDSIGNAL pair with its reason on the same line. No line of any RTL file moves. The SRAM simulation model (rtl/sram_models) keeps its timescale; it is not synthesized, and the testbench Makefiles pass --timescale 1ns/1ps.

## Synthesis (openlane2 image pinned by digest, OpenLane 2.3.10, Yosys 0.46, flow up to Yosys.Synthesis)

netlists.txt:

| run | RTL | netlist SHA16 | lines | cells | lint warnings |
|---|---|---|---|---|---|
| s1724_base | 246fc72, unedited | ee2ad79bea12a5c8 | 120,288 | 15,300 | 443 |
| s1724_fix | lines deleted and added (rejected) | 31f7f716aaa09132 | 121,765 | 15,360 | 0 |
| s1725_keep | this change | ee2ad79bea12a5c8 | 120,288 | 15,300 | 0 |

The signed-off run p51_19ns (step 06-yosys-synthesis) has the same SHA16, ee2ad79bea12a5c8. check_synth_keep.txt: 2,715 flip-flops, 11 SRAM macros, Yosys 0.46, RESULT PASS.

## Finding: synthesis depends on source line positions

The rejected version (lint_fix_moved_lines_rejected.patch) deleted the 12 timescale lines and added 4 comment lines. It changed nothing Yosys reads as logic, yet the netlist changed: 60 more cells, same 2,715 flip-flops and 11 SRAMs. Keeping every line in place gives the signed-off netlist byte for byte. So the Yosys 0.46 result depends on where code sits in the source files, most likely through line numbers in internal object names that set processing order (not traced further). The signed-off database is tied to the exact source text: an edit that moves lines, even in comments, needs a new synthesis comparison before it can claim the signoff.

## RTL simulation

tb/test_top, test_real_mnist, Verilator (the Makefile default), N_IMAGES=3, run on the patched clone and on an unedited clone of 246fc72 (scripts/rtl_sim_vs_control.sh): both pass 7 of 7 tests, and the image lines (result and cycle count) are identical (sim/fix.*.txt, sim/base.*.txt, full logs in sim/).

## Found on the way, not fixed here

- tb/test_top/Makefile puts Verilator flags (--timing, --timescale) in EXTRA_ARGS, so SIM=icarus stops at iverilog option parsing (sim/rtl_sim_3_images_icarus_makefile_flags.log).
- tb/test_top/run_500.log reports 65,773 cycles for images 0 to 2; the current RTL reports 68,866. The tracked log comes from an older RTL.
- The first simulation attempt (rtl_sim_3_images) failed 4 tests on the MNIST data file, which is not tracked and was missing from the fresh clone (sim/rtl_sim_3_images_verilator_missing_data.log); rtl_sim_vs_control links the data in.
