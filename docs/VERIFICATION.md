# Verification

This page says how the RTL and the netlists are checked, and what each test asserts.
Results are in docs/RESULTS.md.
The headline checks are in docs/VERIFY.md, which reads 15 of the evidence folders named on this page: accuracy_fp32_10k_2026-10-28, drc_record_s2b_2026-11-20, equivalence_s2b_2026-10-29, equiv_casesplit2_1452_s2b_2026-11-24, equiv_casesplit2_1454_1462_s2b_2026-11-24, gls_sdf_500_max_ss_s2b_2026-12, gls_sdf_500_s2b_2026-12-04, gls_sdf_50img_s2b_2026-11-23, gls_sdf_checks_s2b_2026-12-04, gls_sdf_img180_interp_s2b_2026-12-21, gls_sdf_minff_50img_s2b_2026-11-24, gls_sdf_sram_sample_s2b_2026-12-05, ir_em_s2b_210_2026-11-28, lvs_transistor_s2b_2026-11-20, sta_est_9corner_s2b_2026-10-30.

Tools: cocotb 2.0.1, Verilator 5.048, Icarus Verilog 11.0. Run `make` inside a
folder; `MODULE=<file>` picks a test file other than the folder's default.

## Unit and block tests

| Folder | Simulator | Top | Default module | Tests |
|---|---|---|---|---|
| tb/test_mac | Icarus | mac_unit | test_mac | 7 |
| tb/test_mac_unit | Verilator | mac_unit | test_mac_trace | 1, plus 1 in test_mac_unit |
| tb/test_axi | Icarus | axi_lite_slave | test_axi | 8, plus 4 in test_axi_protocol |
| tb/test_weight_buffer | Verilator | weight_buffer | test_weight_buffer | 2 |
| tb/test_conv | Verilator | conv_tb_top | test_conv | 5 |
| tb/test_fc | Verilator | fc_tb_top | test_fc | 4 |
| tb/test_pool | Verilator | mnist_cnn_top | test_pool | 5 |
| tb/test_scoreboard | Verilator | mnist_cnn_top | test_scoreboard | 1 |

tb/test_hostx has no Makefile. tb_hostx.v runs in Icarus with the command in docs/evidence/directed_hostx_s2b_2026-12-24/compile.log. It sends weight words before the first start and with w_loaded forced to 14,344, its value after an image.

test_mac covers pipeline latency, a single MAC, accumulation over 9 inputs, clear
with no stale product, negative weights, negative times negative, and 50 random
single MACs. test_mac_trace runs two taps (bias 1000, 10 x 5 and 2 x 3) and asserts
the final accumulator is 1056, small enough to check every printed line by hand.
test_mac_unit (`MODULE=test_mac_unit`) drives one filter's 9 taps with conv_engine's
own CLEAR, ADDR0, ADDR1, RUN, DRAIN timing and checks the accumulator and valid_out
every cycle.

test_axi checks the start pulse, the status and result reads, B held until BREADY,
and the four split-channel cases added with the AXI fix (DECISIONS.md DEC-13):
address before data, data before address, a second write held until the first B is
taken, and read data held while R is pending. The last four fail on the slave in
tag signoff-19ns-2026-10-15.

test_weight_buffer covers the two cases behind the same-cycle read and write
warnings: the read port parked on a word the loader is writing, and a live read of
one bank in the cycle the other bank's same offset is written.

test_conv and test_fc run the engines against the real SRAM buffers. test_conv
checks conv1 at its first and last positions, conv2 over 8 channels at its first
position and with filter bases that cross into weight bank 1, and conv2 then conv1
back to back. test_fc checks FC1 at base 1224 with 400 taps, FC2 at base 14024 with
32, a neuron that wraps the 2,048-byte weight window, and two neurons back to back.
Every accumulator is compared with bias plus the signed dot product computed in
Python.

test_pool runs the full design and watches the feature_buffer write
bus: write counts and addresses, every POOL1 and POOL2 output equal to the 2x2 max
of the conv values the RTL itself wrote, all four window positions exercised by the
stimulus, and no output outside the ReLU clip range of 0 to 127.

## Full design

tb/test_top runs mnist_cnn_top over AXI4-Lite with the real weight stream.

| Module | Tests | What it checks |
|---|---|---|
| test_real_mnist (default) | 7, one skipped | test_real_mnist_images: the first N_IMAGES MNIST test images (default 50); each RTL digit must equal the digit of the bit-exact INT8 model in model/full_golden_model.py. test_slow_host and test_stalled_host: image 0 with 0 to 40 idle clocks before every weight word, and with 50,000-clock host pauses during conv and fc; the result must not change. test_weight_stream_waits logs the clocks spent waiting on weights. test_distinct_patterns and test_check_buffer_contents are diagnostics. test_trace_conv1_timing is a signal dump and is skipped. |
| test_coverage_gaps | 3 | Unmapped and unaligned AXI addresses; saturation and the digits 8 and 9; every state and state change of the five state registers over one inference (written as JSON) |
| test_layer_cycles | 1 | Clocks spent in each layer |
| test_gls_list | 1 | The images in a list on a gate-level netlist; each digit must equal the golden digit |
| test_back_to_back | 1 | Images one after another with no reset between them; each digit must equal the golden digit |
| test_directed | 5 | Done pulse and back-to-back runs, slow polling, reset during a run, start while busy (the run is expected not to finish), and 0 written to the start bit |
| test_directed2 | 8 | Short, long and paused weight streams, a pixel write while busy, saturation, boundary pixels, a small FC2 margin, and reset during load |
| test_random_init | 1 | Images from a random power-up state |

A 500-image run is `N_IMAGES=500 make`, about 20 s per image on Verilator
(docs/evidence/regression_500_2026-09-23.log).

common/mnist_input.py holds the one input quantizer and MNIST loader that every test
uses; its self-test compares the quantizer with the float32 torchvision path on all
256 byte values. tb/hex_paths.mk gives the weight and bias file paths, and a build
without them fails.

## Last full run

2026-12-30, on a fresh clone of 8fa4a30: 49 of 50 cocotb tests pass, 1 is skipped and none fails. test_real_mnist gives the label on 50 of 50 images, and test_hostx gives the result of 24 December ([tb_rerun_8fa4a30_2026-12-30](evidence/tb_rerun_8fa4a30_2026-12-30)). Gate-level, formal and test_rtlx runs, and five modules of tb/test_top, were not part of it.

The run before it:

2026-11-26, every tb Makefile on a fresh clone of 49170e8, one entry at a time
(docs/evidence/tb_rerun_49170e8_2026-11-26): test_mac 7/7, test_mac_trace 1/1,
test_mac_unit 1/1, test_axi 8/8, test_weight_buffer 2/2, test_conv 5/5, test_fc 4/4,
test_pool 5/5, test_real_mnist 6 passed and 1 skipped with 50 of 50 images matching the
golden digit, test_coverage_gaps 3/3, test_layer_cycles 1/1, test_scoreboard 1/1 and
test_assert 1/1. test_mac_unit failed as first written: its drain loop read the
accumulator one cycle early. The fix adds await ReadOnly() to the test; the RTL is
unchanged. test_gls_list was not part of this rerun; it passed on images 0, 1 and 2 in
the run of 2026-10-21 and 2026-10-22. The 500-image run of 2026-10-22 on the RTL with the
AXI fix gives 497 of 500, the same three misses as before the fix and every digit equal
to the golden model (docs/evidence/regression_500_2026-10-22.log).

## Reset assertions

docs/evidence/reset_assertions_rtl_2026-12-25/rst_asserts.sv checks the reset synchroniser. A plain `make` in tb/test_assert does not include it. This runs it on image 0:

    cd tb/test_assert && make clean
    SB_OUT=/tmp/scoreboard.json make SB_DEFS="$PWD/../../docs/evidence/reset_assertions_rtl_2026-12-25/rst_asserts.sv"

With `-DCANARY_RSTLOW ` in front of the path, after another `make clean`, the run must fail with A_RSTLOW.

## Gate level

tb/test_top/Makefile.gls runs the same tests on a synthesized or routed netlist under
Icarus, with the sky130 cell models and the SRAM model:

    make -f Makefile.gls NETLIST=<netlist.v> CELLS="<the run's CELL_VERILOG_MODELS>" \
         N_IMAGES=10 COCOTB_TEST_FILTER=test_real_mnist_images

The cell models are compiled with `-DFUNCTIONAL -DUNIT_DELAY=#1`: one time unit of
delay per cell, no timing checks, no SDF. These runs check function; the SDF runs below check timing.
Runs recorded as zero-delay before 2026-10-21 used the same setting (DECISIONS.md
REF-06). A synthesis-netlist run takes about 29 minutes per image
(docs/evidence/gls_2d81b63/gls_10img_results.txt).

Timing simulation with SDF covers images 0 to 499 at max_ss and at min_ff, and every digit equals the INT8 model. The max_ss set checks the standard cells and the SRAM setup and hold, applies the SRAM read delay of the SDF and reports 0 violations. The min_ff set checks the standard cells alone, with 0 violations. Four images at min_ff ran again with the SRAM checks and the read delay, also with 0 violations. A 40-run sample adds the SRAM and reset checks at both corners: 0 violations on the SRAMs, and 4 reset-release reports in each min_ff run, which are simulator errors (W-GLS-RST).

| Runs | Corner | Images | Match | Cell checks | SRAM checks | Reset checks | SRAM read delay from the SDF | Evidence |
|---|---|---|---|---|---|---|---|---|
| unit delay, no SDF | none | 500 | 500 | no | no | no | no | gls_ud_500_s2b_2026-11-26 |
| SDF, final set | max_ss | 500 | 500 | yes | yes | not usable | yes, typical | gls_sdf_500_max_ss_s2b_2026-12 |
| SDF, earlier set | max_ss | 500 | 500 | yes | no | no | no | gls_sdf_500_s2b_2026-12-04, replaced by the final set |
| SDF | min_ff | 500 | 500 | yes | no | no | no | gls_sdf_500_s2b_2026-12-04, image 180 in gls_sdf_img180_interp_s2b_2026-12-21 |
| SDF, sample | max_ss and min_ff | 20 at each | 40 of 40 | yes | yes | yes, 4 simulator errors per min_ff run | no | gls_sdf_sram_sample_s2b_2026-12-05 |
| SDF, with the read delay | min_ff | 4 | 4 | yes | yes | not usable | yes, typical | gls_sdf_minff_delay_s2b_2026-12-27 |

The simulated netlist e76b4211ceb53944 is the final netlist 23871c2910780f15 with 22 names changed (gls_inputs_s2b_2026-12-25). The typical SRAM read delay is 0.394 ns; image 0 still matches at 3.55 ns and fails at 4.73 ns (gls_sram_read_delay_2026-12-21). The SDF sets that do not apply it read the SRAM at the 3 ns fixed in their models, inside that 3.55 ns (gls_sram_model_delay_s2b_2026-12-27). The compiled simulator crashes on image 180 at min_ff (gls_cvc_crash_img180_2026-11-29), so that image ran in interpreted mode. The sets without SRAM and reset checks left 2,340 SDF entries unmatched at each corner, 2,332 of them on the SRAM model and 8 on the two reset flops (gls_sdf_checks_s2b_2026-12-04). In every gate-level set the testbench holds the flop _29394_ (base_r[0]) at 0 for five clocks under reset, because the simulator cannot clear its power-up X (gls_sdf_50img_s2b_2026-11-23).
Equivalence of the synthesis netlist to the RTL is
proved by a register cut, not by simulation (DECISIONS.md LIM-05).

Synthesis mapping had no clock-period target. ABC ran the DELAY 3 recipe with the period placeholder `{D}` unfilled
(yosys-synthesis.log line 5984 sources DELAY_3.abc, lines 6 and 13). Timing was closed in
placement, CTS and routing.
Yosys re-encoded six state registers to one-hot during synthesis (u_fsm.state, u_fsm.sub, u_conv.state, u_fc.state, and the counters pool_total and u_conv.num_channels_r), so in gate-level simulation those registers do not hold the RTL state values. The default arm at rtl/control/fsm_controller.v:592 is written for the six 4-bit codes the RTL does not use. No test puts the one-hot netlist in an illegal code, so recovery from one without a reset is not shown.

## Rules

- Run every tb/* Makefile after any RTL or testbench change.
- A testbench run that prints no TESTS= line has failed.
- make deletes results.xml when it starts, so never run two simulations in one folder
  at once; two concurrent gate-level runs once wrote into one log.
- CI has three workflows, each run on push and pull request. synth.yml synthesizes in the
  OpenLane image and checks 2,753 flip-flops, 11 SRAM macros, 0 lint errors and Yosys 0.46.
  unit_tests.yml builds Icarus and Verilator and runs scripts/ci/run_unit_tests.sh, which
  fails a testbench on any SHADOW MISMATCH. formal.yml runs the AXI4-Lite proof, its cover
  and a mutant that must fail (the AXI4-Lite row of the table below). All three are
  defined, but none has run on GitHub in its current form. For synth.yml,
  D-070 records run 39658578253 as passed on GitHub on 2026-10-22. The workflow changed
  on 2026-12-05 (dce0c19) and has not run since; the repo has no remote now.

EQY and its PDK model helper are installed by env/install_formal_tools.sh.

## Rerun rules

What each kind of change forces before the layout can be called signed off again. The last column is the record for the s2b post-route ECO, which is a row 4 change.

| # | change | checks it forces | s2b record |
|---|---|---|---|
| 1 | RTL | lint; RTL regression against the INT8 model; RTL-to-synthesis equivalence; then rows 2 and 3 | RTL unchanged by the ECO |
| 2 | synthesis rerun, same RTL | RTL-to-synthesis equivalence; then row 3 | synthesis unchanged by the ECO |
| 3 | place and route rerun, same synthesis netlist | synthesis-to-final equivalence; STA at 9 corners with the SRAM estimate libraries; SDF gate-level simulation; Magic and KLayout DRC; LVS; antenna; static IR and EM | |
| 4 | post-route ECO (resize, buffer, diode) | everything in row 3: cells and routes change | equivalence_s2b_2026-10-29; sta_est_9corner_s2b_2026-10-30; gls_sdf_s2b_2026-11-03, gls_sdf_500_max_ss_s2b_2026-12, gls_sdf_sram_sample_s2b_2026-12-05; magic_drc_hybrid_s2b_2026-11-17, magic_drc_gds_s2b_2026-11-17, drc_klayout_full_s2b_2026-11-19; lvs_scope_s2b_2026-11-19, lvs_transistor_s2b_2026-11-20; drc_record_s2b_2026-11-20, sram_antenna_s2b_2026-11-19; ir_em_s2b_210_2026-11-28, pg_checks_s2b_2026-12-22, em_limits_s2b_2026-11-19 |
| 5 | metal-only ECO, no cell change | LVS; DRC; antenna; synthesis-to-final equivalence; STA at 9 corners (parasitics change) | not used |
| 6 | SDC only | STA at 9 corners; check_timing | not used on the SDC of record; what-if SDCs are separate runs |
| 7 | library or corner model | STA at 9 corners; regenerate SDF and rerun gate-level simulation | not used |

## Verification plan

The logic of the RTL last changed on 2026-10-27, and the RTL of record is tree 568846fc (commit d2ce806). Commit 3fd221f of 2026-12-13 changed only comments and gives tree 068e4c16. "Current" means the check ran on that RTL or on a netlist built from it. Folder names with ede98fd carry the pre-rewrite ID of commit 0c99b5e; both have rtl tree 568846fc (s2b_record_counts_2026-11-17/rtl_and_sdc_of_record.txt:1-2).

| feature | check | runs on | current | record |
|---|---|---|---|---|
| whole inference: conv1, pool, conv2, fc1, fc2, requantizer | 10,000 images, digit equal to the INT8 model | RTL | yes | rtl_regression_10k_s2b_2026-11-24, rtl_regression_sharded_2026-11-20, rtl_regression_ede98fd_2026-10-28 |
| back-to-back images after one reset | 10 images, no stale read | RTL | yes | back_to_back_rtl_2026-11-19 |
| model accuracy and quantization cost | FP32 and INT8 on 10,000 images | model, RTL on 10,000 | yes | accuracy_fp32_10k_2026-10-28, rtl_regression_10k_s2b_2026-11-24 |
| testbench catches a wrong result | accuracy canary | RTL testbench | yes, rerun on the RTL of record | tb_accuracy_canary_2026-10-03, tb_accuracy_canary_s2b_2026-11-21 |
| lint | Verilator lint, flow step of the s2b run | RTL | yes, 0 warnings and 0 errors with 24 lint_off lines in the source (row lint pragmas) | lint_s2b_2026-11-20, lint_fix_2026-10-15 |
| code coverage | Verilator line and toggle coverage, 5 images: line 113/125 (90.4 %), toggle 8,120/9,412 (86.3 %), branch 247/252 (98.0 %), expression 85/90 (94.4 %); the 29 lines under 10 hits explained; FSM arcs not extracted | RTL | yes | coverage_s2b_2026-11-22, coverage_2026-10-02 (earlier RTL) |
| synthesis matches RTL | register-cut equivalence; 6,092 of 6,092 proven: a case split on the multiplier constant, then a split on bits 27 and 28 of rq_x_r for rq_prod_r[28] to [33] at 27743 | synthesis netlist | yes | equivalence_s2b_2026-10-29, equiv_casesplit_s2b_2026-11-22, equiv_casesplit2_1452_s2b_2026-11-24, equiv_casesplit2_1454_1462_s2b_2026-11-24 |
| final netlist matches synthesis | miter UNSAT with a SAT canary | final netlist | yes | equivalence_s2b_2026-10-29 |
| function with layout timing | SDF simulation, images 0 to 499 at max_ss and at min_ff; CVC applies all 61,558 interconnect delays, the 94 whose source is a top-level input port as PORT MIPD delays (warning 3106; largest 0.118 ns on clk, common to every flop); SRAM checks applied on all 500 at max_ss and in a 40-run sample at both corners, whose 4 reset-release reports in each min_ff run are simulator errors (W-GLS-RST) | final netlist | yes | gls_sdf_500_max_ss_s2b_2026-12, gls_sdf_500_s2b_2026-12-04, gls_sdf_img180_interp_s2b_2026-12-21, gls_sdf_s2b_2026-11-03, gls_sdf_50img_s2b_2026-11-23, gls_sdf_minff_50img_s2b_2026-11-24, gls_sdf_sram_sample_s2b_2026-12-05 |
| AXI4-Lite protocol | protocol monitor and scoreboard (3 random seeds); SymbiYosys proof by k-induction, depth 20; RTL mutants caught by both | RTL | yes | axi_protocol_monitor_2026-11-21, axi_formal_2026-11-21 |
| host timing | randomized host, 50 images: AW/W skew, BREADY and RREADY stalls, weight-stream gaps and stalls, random polling and resets | RTL | yes | random_host_skew_s2b_2026-11-22 |
| metal-only ECO keeps the function | flop-cut miter on two edited copies of the final netlist: pin swap UNSAT, planted mux swap SAT | final netlist | yes | eco_equiv_planted_s2b_2026-11-22 |
| internal assertions, X checks, scoreboards | Icarus 4-state X count, 50 images; bind-file assertions on state, w_loaded, clip range, AXI holds, buffer collision and read before write, with canaries for all but the AXI read hold; layer scoreboard (conv1, pool1, conv2, pool2, FC1, FC2) on 500 images; shadow checkers on in tb/test_top with a failing canary; 9 of 9 injected faults caught | RTL | yes | rtl_xcheck50_s2b_2026-11-23, assertions_s2b_2026-11-22, buffer_assertions_s2b_2026-11-22, scoreboard_500_s2b_2026-11-23, shadow_fault_injection_s2b_2026-11-22, shadow_regression_s2b_2026-11-22 |
| static IR repeatability | VSS worst drop over seven runs with identical inputs 1.959 to 2.001 mV (ir_em_s2b_210_2026-11-28/README.md table; per-point CSVs not tracked); the logs print 1.96 to 2.00 | final layout | yes | ir_em_s2b_210_2026-11-28 |
| lint pragmas | 24 lint_off lines, 46 pragma lines with their lint_on pairs, in 10 files; with them stripped the same Verilator 5.048 lint gives 25 warnings (9 PINCONNECTEMPTY, 11 UNUSEDSIGNAL, 4 WIDTHEXPAND, 1 WIDTHTRUNC) against 0 as is (summary.txt:3, :9, :10) | RTL | yes | lint_pragmas_2026-12 |
| SRAM checks fire in SDF simulation | sram1fault: 48,124 SRAM setup and hold violations reported, yet the digit matches because the model sets dout to X and the next read overwrites it, so a pass needs a digit match and 0 violations (summary.txt:3) | final netlist | yes | gls_checks_rerun_s2b_2026-12 |
| parasitic annotation | 243 driver pins without parasitics at max_ss: 88 SRAM dout0 (unused port), 0 dout1, 33 tie HI and 11 tie LO outputs that nothing uses, 111 clkload X or Y, 0 other (unannotated_classes.txt:1-7) | final layout | yes | pg_checks_s2b_2026-12-22 |
| SRAM supply vias | via5_6 inside each SRAM outline in the final DEF: 22 VDD on each of the 11, 22 or 24 VSS; 242 VDD and 252 VSS in total (sram_vias.txt) | final layout | yes | pg_checks_s2b_2026-12-22 |
| IR budget split | 30 mV static and 60 mV dynamic of a 90 mV budget, a stated assumption (ir_budget_s2b_2026-11-19/README.md:3), committed in af03a0d about an hour after the static result in a0ec2b2 | - | yes | ir_budget_s2b_2026-11-19 |
| timing at supply minus drop | At ss_100C_1v40 and max RC the worst setup is -5.2999 ns and TNS -224.6143 ns, against +0.7534 ns and 0 at 1.60 V, so 1.40 V is not claimed. Logic only: the SRAM library stays at 1.60 V. A straight line between the two points loses 30.3 ps per mV, which leaves 0.63 ns at the static 3.99 mV and reaches 0 at 24.8 mV. The droop estimate goes up to 52.62 mV, so timing under that droop is not shown | final layout | yes | sta_supply_1v40_s2b_2026-12-23 |

## Bring-up plan

There is no tape-out in this version (DEC-15). This is the plan for a first part. The register map, the host sequence and the limits of clk and rst are in [HOST_INTERFACE.md](HOST_INTERFACE.md).

What has to exist before a tape-out:

| Item | State in this version | Where |
|---|---|---|
| Pad ring, seal ring, ESD, Caravel wrapper, top-level STA, shuttle precheck | none | DEC-15 |
| Metal fill and minimum density | not run; maximum density 0 items | W-DENSITY |
| SRAM timing at SS and FF | estimate libraries; the SRAM was never characterized there | LIM-01 |
| Scan and memory BIST | none | DEC-14, REDESIGN.md |
| Host clock | the host must share the one clock, there is no CDC | DEC-18 |
| Reset | asynchronous assert, release through 2 flops. The release from the second flop meets setup and hold at 10 corners (worst +1.0416 / +0.2651 ns). rst itself is a false path; timed anyway, removal would be -1.1424 to -3.1478 ns at the 9 corners and -3.6693 ns at -40 C and 1.60 V, which is why the synchroniser is there. Gate-level simulation cannot check recovery and removal | W-RSTSYNC, LIM-03 |
| -40 C at 1.60 V | not claimed | DEC-21 |

Inputs: the MNIST test images from scripts/get_mnist.sh, checked against four sha256 values, and the weights in weights/hex.

Pass: at a given period and supply, done arrives on every image, the digit equals the INT8 model's, and STATUS and RESULT follow the register map. With a host that keeps up, done arrives about 347,627 clocks after start.

1. Measure the supply current with the clock stopped and rst high. The estimate at nom_tt, 25 C is 0.2096 mW of leakage, 0.2094 mW of it in the SRAMs. That is twice the 0.1047 mW of their library (lowpower_case_s2b_2026-11-22).
2. Start the clock at 20 ns with 45 to 55 % duty cycle, the range timed in sta_host_duty_s2b_2026-11-19. Hold rst high for 10 clocks, a chosen length, then release it.
3. Read 0x4, 0x0 and 0xC. All three should read 0. This tests the AXI read path first.
4. Run image 0. Expect done and digit 7.
5. Run the 10,000 test images and compare every digit with the model.
6. Measure the supply current during a run. The simulated average at nom_tt is 41.159 mW (activity_power_s2b_2026-11-18). The SRAM library sets 26.862 mW of it, a fixed energy per clock, so a lower reading is not by itself a fault.
7. Step the period down from 20 ns in 0.5 ns steps at 1.60, 1.80 and 1.95 V, and record the first period that fails. Static timing has zero setup slack at 14.7466 ns at max_ss (DEC-20).

If a part fails, busy, done and the digit are all that can be read, so change the conditions:

- No done: check that all 3,586 weight words were accepted, then the misuse table of HOST_INTERFACE.md, then reset and try again.
- Wrong digits on some images: lengthen the period and raise the supply. A failure that moves with them is timing.
- Wrong digits on every image at a long period: check the weight files against their hash and the pixel format first.
