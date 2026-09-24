# RESULTS

mnist_cnn_top -- INT8 MNIST CNN accelerator, sky130A, OpenLane 2.3.10.
Standing summary. Last updated 2026-09-08.

Read this first. docs/FINDINGS.md is the analysis; docs/HARNESS.md is the
verification registry; this file is what is true.

Every number below names the file it came from.

==========================================================================
WHAT DOES NOT EXIST
==========================================================================

Stated first because it bounds everything else.

  No routed result on the nine-macro design. Detailed routing reached
  267,885 violations at iteration 5 of a configured 64 and was terminated
  after 9h30m, non-convergent.
      pnr/openlane/runs/RUN_2026-08-29_00-51-54/45-openroad-detailedrouting/
      openroad-detailedrouting.log

  No DRC. No LVS. No parasitic extraction. No signoff STA. No IR drop.
  No GDS. Twenty-three flow steps downstream of detailed routing never
  executed; their directories do not exist in that run.

  Three timing corners, all TT: nom_tt_025C_1v80, min_tt_025C_1v80,
  max_tt_025C_1v80. SS and FF cannot be evaluated -- sky130_sram_macros
  ships exactly one Liberty file, TT_1p8V_25C. This is a PDK constraint,
  not a configuration choice.
      pnr/openlane/runs/RUN_2026-08-29_00-51-54/resolved.json

  The routing failure cause is undetermined. Seven mechanisms were tested
  against on-disk artifacts and eliminated (FINDINGS section 2). What
  remains is macro count (3 vs 9) confounded with macro-blocked layer
  fraction (15.8-29.5% vs 40.0%). No run exists at nine macros and low
  blocked fraction, so the two cannot be separated from what is on disk.

  No frequency characterisation. 27 of 28 runs are at 30 ns; one at 32 ns
  never finished.

  No gate-level simulation since 2026-08-10, so the 3,536 timing repair
  buffers, 102 hold delay gates and 57,298 antenna diodes in the current
  netlist have never been simulated.

  No coverage figure. tb/test_top/coverage.dat is 0 bytes.

  The only fully-closed 9-corner signoff in the project belongs to a
  RETIRED 3-macro configuration whose macro abstracts were 52 polygons on
  one layer with no Liberty and no SPICE model.
      archive/superseded_runs/RUN_2026-07-28_16-58-26/final/metrics.json

==========================================================================
FUNCTIONAL VERIFICATION
==========================================================================

  497 / 500 real MNIST test images correctly classified.
  Mismatches: [(340,5,3), (449,3,5), (460,5,9)]
      tb/test_top/run_500.log, line 1022
      2026-09-06, 1,675,800,090 ns simulated, 10,776 s wall (3.0 h)

  IDENTICAL TO THE PRE-SRAM BASELINE, IMAGE FOR IMAGE.
      docs/evidence/regression_500_postfix_2026-08-12.log, line 1020
      Same rate, same three images, same predicted classes.

  Between those two runs the entire memory subsystem was replaced: three
  hand-built abstracts with no Liberty became nine OpenRAM
  sky130_sram_1kbyte_1rw1r_8x1024_8 macros with 2-cycle registered reads,
  X-on-deselect, and a falling-edge dout1. conv_engine.v and fc_layer.v
  both carry capture-index fixes forced by that latency change;
  feature_buffer.v and image_buffer.v were rewritten as SRAM wrappers.

  THE SRAM TRANSITION IS FUNCTIONALLY TRANSPARENT.

  Per DEBUG_JOURNAL D-016, those three misses are quantisation losses that
  the fixed-point Python reference reproduces exactly, image for image --
  not RTL defects. The Python model scores 99.02% INT8 over the full
  10,000-image test set (docs/accuracy_report.txt); 500 images is 5% of it.

  test_real_mnist_images reports FAIL because `assert correct == N_IMAGES`
  demands 500/500. The number to read is the RESULT: line. The other three
  testcases PASS, including test_distinct_patterns -- output varies with
  input data, a diagnostic that had never passed on the SRAM design.

  Canonical harness: tb/test_top/, 10 ns clock, first N images of
  t10k-images-idx3-ubyte, no shuffle. sim_top/ is RETIRED as of
  2026-09-06 -- every artifact in it predates the SRAM model by at least
  7 hours. See docs/HARNESS.md.

==========================================================================
EQUIVALENCE CHECKING
==========================================================================

First equivalence check in the project's history, 2026-09-07.
Before this, RUN_EQY was false in all 28 runs on disk and nothing
connected the netlist to the RTL -- while synthesis performs two
`retime {D}` passes (06-yosys-synthesis/DELAY_3.abc).

  169 partitions
   73 PROVED
    0 unhandled cells
    0 errors
    1 not equivalent  -- analysed below, and it found a real defect
      remainder bounded-unknown; the run hit a 90-minute cap with 15
      partitions never attempted
      docs/evidence/eqy_2026-09-07/verdicts.txt   (114 lines)
      docs/evidence/eqy_2026-09-07/partition.list

  Proved outright:
    the complete AXI4-Lite slave interface -- s_rdata bits, s_bresp,
      s_bvalid, s_awready, s_arready
    the entire nine-domain reset tree -- rst_synced, rst_axi, rst_bload,
      rst_conv, rst_fc, rst_fsm, rst_pooltot, rst_maxpool, including every
      hand-instantiated buffer
    both MAC pipelines' control stages -- s1_clear, s1_valid, s2_clear,
      s2_valid in u_conv.u_mac_array.u0 and u_fc.u_mac
    the conv_bank_sel replicas

  Scripts and the counterexample are preserved:
      docs/evidence/eqy_2026-09-07/final.eqy
      docs/evidence/eqy_2026-09-07/v0_openlane_generated.eqy
      docs/evidence/eqy_2026-09-07/gold.ys, gate.ys, combine.ys
      docs/evidence/eqy_2026-09-07/is_conv2_state_bank_counterexample.log

  Tooling is NOT in this repo. eqy v0.68-2-g4a72eb9 and
  eqy.formal_pdk_proc were hand-installed into /usr/local/bin.
      scripts/install_formal_tools.sh reproduces that.

==========================================================================
THE DEFECT FORMAL FOUND
==========================================================================

EQY reported `partitions not equivalent` on u_fsm.is_conv2_state_bank --
the only definite negative in the run. Following it refuted the stated
mechanism of FIX T-01.

That fix duplicated a comparator in fsm_controller.v:

    (* keep = "true" *) wire is_conv2_state_addr = (state == ST_CONV2);
    (* keep = "true" *) wire is_conv2_state_bank = (state == ST_CONV2);

and its comment claimed this gives "two low-fanout nets instead of one
high-fanout net", crediting it with fixing 3 setup violations (worst
-0.572 ns) at max_ss_100C_1v60.

The netlist shows otherwise.
    pnr/openlane/runs/RUN_2026-08-29_00-51-54/43-openroad-resizertimingpostgrt/
    mnist_cnn_top.nl.v

    is_conv2_state_addr is a FLIP-FLOP output -- dfxtp_2 _58342_, line
      165620 -- not the combinational comparator the RTL declares. It
      carries four repair buffers (fanout3053, 3054, 3055, 3059) and two
      antenna diodes. It is the high-fanout net.

    is_conv2_state_bank is DANGLING. Driven by buf_2 _59663_, line 169499,
      read by nothing. Two occurrences in the entire netlist: its
      declaration at 31140 and its driver.

    all three u_cbsbuf_* take net3053 / net3058, both fed by those repair
      buffers, every one of which takes .A(u_fsm.is_conv2_state_addr).

(* keep = "true" *) preserved the WIRE NAME, not the redundant logic cone.
Synthesis merged the duplicate. The fanout WAS split -- by the resizer's
repair_design pass -- not by the RTL duplication.

The design is functionally correct: every consumer traces to one source.
The documented mechanism is not what happened, and whatever fixed those
3 setup violations, it was not this.

48-checker-disconnectedpins would likely have caught the dangling net. It
sits after the detailed routing that never converged, so equivalence
checking found it first.

==========================================================================
CLOCK PERIOD
==========================================================================

30 ns, and as of 2026-09-06 it has a derivation rather than an
inheritance. syn/constraints.sdc carries it in full.

Source: RUN_2026-08-29_00-51-54/44-openroad-stamidpnr-3/max.rpt, nom_tt.

  144 of 1000 reported paths are SRAM-launched half-cycle. All 7 worst
  paths (slack 7.258 to 7.306 ns) start at u_feat_buf.g_sram[3].u_sram;
  the 8th jumps to 8.327 ns. The OpenRAM read port launches on the FALLING
  edge, so every feature-buffer read gets HALF the clock period.

      launch    15.000  falling edge
              +  1.607  clock insertion to g_sram[3]/clk1
              +  0.577  SRAM clk1 -> dout1[1]
              +  1.693  11 repair buffers on u_feat_buf.dout1_bus[25]
              +  0.723  mux4_2 _37509_ (the 8:1 bank output mux)
              +  4.561  ~22 logic stages to _57194_/D      -> 24.161
      capture   30.000  rising edge
              +  2.028  clock insertion                    -> 32.028
              -  0.500  clock uncertainty                  -> 31.528
              -  0.110  library setup                      -> 31.418
      slack = +7.258 ns

      data path, SRAM output to endpoint D:  7.554 ns
      usable half-cycle window:              15.421 ns
      occupancy:                             49.0 %
      minimum supported period at nom_tt:    >= 15.49 ns

The design runs at 30 ns, 1.94x that.

THIS IS HEADROOM AGAINST AN UNMEASURABLE CORNER, NOT A CHARACTERISED
OPERATING POINT. Only TT can be evaluated. On the retired 9-corner line
the tt-to-ss setup spread consumed 14.8 ns of the 30 ns budget
(baseline_v3b: +14.30 at max_tt, -0.53 at max_ss). Applying that spread to
15.49 ns gives a negative result.

The previous justification was canonical_v2's +4.909 ns at max_ss -- a run
whose three macros had EXTRA_LIBS: None, so roughly 23 KB of memory
contributed no timing arcs at all.

==========================================================================
DESIGN, IN BRIEF
==========================================================================

  Network      28x28 -> CONV1 3x3x1x8 -> POOL1 -> CONV2 3x3x8x16 -> POOL2
               -> FC1 400x32 -> FC2 32x10 -> argmax
               72 + 1152 + 12800 + 320 = 14,344 weights, matching
               weight_rom.v's [0:14343] exactly
  Arithmetic   INT8 activations and weights, INT32 accumulator,
               18-bit requant multiplier, >>> 23, clamp [0,127]
  Compute      5 MAC units -- 4 in conv_engine's mac_array, 1 in fc_layer
  Memory       9 x sky130_sram_1kbyte_1rw1r_8x1024_8
               8 feature-buffer banks + 1 image buffer
               1,829,459 um^2 = 40.0% of core
  Interface    AXI4-Lite, 4-bit address, 32-bit data
  Die          2200 x 2200 um = 4.84 mm^2
  Core         30.36, 32.64 - 2169.82, 2167.84 = 4,568,175 um^2
  Rows         785 x 4651 sites, cut to 1473 fragments after macro placement
  Instances    31,124 standard cells + 9 macros post-synthesis
               162,517 placed at routing, of which 67,034 tap cells and
               57,298 antenna diodes are flow-inserted
  Utilization  0.5269 total / 0.2109 standard-cell
               (design__instance__utilization__stdcell -- stdcell area over
               core minus macro area; verified by division against three
               runs spanning both FP_SIZING modes)
  Timing       setup WNS +7.258 ns, hold WNS +0.0608 ns at nom_tt,
               step 44, pre-DRT
  Power        17.85 mW
  Throughput   335,160 cycles per image at the testbench boundary
               (see HARNESS.md section 3 -- this INCLUDES 1,568 AXI pixel
               writes and a polling loop; the design's own ctrl_start to
               status_done latency has never been isolated by either
               harness)

==========================================================================
PROVENANCE OF THE 2026-08-29 FIGURES
==========================================================================

RUN_2026-08-29_00-51-54 WAS DESTROYED on 2026-09-08 by an `openlane
--overwrite` invocation. See FINDINGS 7A.6. All 45 step directories are
gone, including synthesis, the post-GRT database and the EQY step.

Every figure in this document sourced to that run is preserved as an
EXTRACT in git and is NOT re-derivable from the run itself:

  497/500 and the miss set        tb/test_top/run_500.log            intact
  EQY verdicts, 73 proved         docs/evidence/eqy_2026-09-07/      intact
  partition.list, the .eqy files  docs/evidence/eqy_2026-09-07/      intact
  the is_conv2_state_bank trace   docs/evidence/eqy_2026-09-07/      intact
  clock derivation from max.rpt   quoted in syn/constraints.sdc      SOURCE GONE
  reset-tree figures from max.rpt quoted in docs/RESET_TREE.md       SOURCE GONE
  violation tables, cell reports  quoted in FINDINGS 1.1, 1.2, 3.2   SOURCE GONE
  utilization, instance counts    quoted here and in FINDINGS 3.3    SOURCE GONE

The numbers are not in doubt -- they were read from the files and
transcribed with the file named. But anyone re-checking them against
RUN_2026-08-29_00-51-54 will find an empty directory. Do not treat those
citations as live pointers.

Regenerating the database requires re-running the flow from synthesis. It
should be deterministic; that has not been demonstrated.

sram_v8 and sram_v6 both reached step 44 on the same nine-macro design and
may serve as equivalent databases; the resolved.json diff decides it.

==========================================================================
STATUS OF THE PROJECT'S OWN RECORDS
==========================================================================

Four citations in this repo pointed at files that do not support them.
All four were corrected 2026-09-06; see FINDINGS section 7A.

docs/PROVENANCE.md is RETRACTED and AMENDED. Do not cite it.

Numbers in docs/DESIGN_SUMMARY.md, docs/DEBUG_JOURNAL.md and
docs/plan/MNIST_ASIC_Roadmap_v3.md predate this file where they conflict.
RESULTS.md, FINDINGS.md and HARNESS.md are current.
