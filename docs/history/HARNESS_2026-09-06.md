# docs/HARNESS.md

Verification harness registry.
Created 2026-09-06. Supersedes nothing; no such document existed.

Every claim marked [V] verified from the named file, [I] inferred with the
derivation stated, [G] guess.

--------------------------------------------------------------------------
1. STATUS
--------------------------------------------------------------------------

CANONICAL   tb/test_top/            test_real_mnist.py
RETIRED     sim_top/                test_top.py, retired 2026-09-06

Canonical status was provisional on the 500-image run of 2026-09-06.
That run returned 497/500 with miss set [(340,5,3),(449,3,5),(460,5,9)],
identical to 2026-08-12 image for image. CONFIRMED -- see section 5.

Two cocotb harnesses have coexisted since Jun 2026. No document has ever
stated which is authoritative. Both produce cycle counts. They run at
different clock periods, measure different boundaries, and their numbers
have been quoted interchangeably.

sim_top/ is retired because every artifact in it predates the SRAM
transition:

  sim_top/test_top.py             2026-08-10 22:10   [V]
  sim_top/results.xml             2026-08-11 22:10   [V]
  sim_top/coverage.dat            2026-08-11 22:10   [V]  1,287,454 B
  sim_top/run5.log                2026-07-22 13:03   [V]  82.9 MB
  sim_top/tb_strict, tb_xmask     2026-08-18 10:33   [V]
  sim_top/mnist_cnn_top_compiled  2026-08-05 13:51   [V]

  rtl/sram_models/ written        2026-08-18 17:38-17:49   [V]

The newest sim_top/ artifact predates the SRAM model by 7 hours. Nothing
in that directory has ever exercised the nine sky130_sram macros. [V]

--------------------------------------------------------------------------
2. THE TWO HARNESSES
--------------------------------------------------------------------------

                        tb/test_top/            sim_top/  (RETIRED)
  -----------------------------------------------------------------------
  Test module           test_real_mnist.py      test_top.py
  Simulator             verilator 5.048         verilator
  Clock period          10 ns                   30 ns
  Image set             t10k-images-idx3-ubyte  10 demo images
                        first N, no shuffle
  N                     env N_IMAGES, dflt 50   10
  Pass criterion        assert correct==N       all 10 must pass
  Includes SRAM model   YES                     NO
  Timing support        --timing (required)     not established
  Coverage              disabled 2026-09-06     coverage.dat 1.29 MB
  Last result           50/50, 4/4 PASS         unread
                        2026-09-06

[V for every row from Makefile, test source, and directory listing]

2.1 Why tb/test_top/ is canonical

Its Makefile lists rtl/sram_models/sky130_sram_1kbyte_1rw1r_8x1024_8.v
first, with the comment that image_buffer.v and feature_buffer.v
instantiate it and verilator has no library search path. [V] It also
passes --timing, with the comment that --no-timing would collapse T_HOLD
to zero, blocking-assign X to dout1 in the same region as the posedge, and
every consumer would sample X. [V]

sim_top/ has neither. It cannot elaborate the current design.

2.2 The clock-period disagreement

sim_top/test_top.py:9 reads:

    CLK_PERIOD = 30   # 33.33 MHz - matches signoff SDC (was 10 = 100 MHz,
                      # unfounded)                                      [V]

tb/test_top/test_real_mnist.py:103 reads:

    cocotb.start_soon(Clock(dut.clk, 10, units="ns").start())           [V]

The retired harness carries a comment calling the canonical harness's
clock period "unfounded." Neither document states which is intended.

2.3 The clock period is not neutral for the SRAM model

sky130_sram_1kbyte_1rw1r_8x1024_8.v uses ABSOLUTE delays, not fractions
of the clock: [V]

    parameter DELAY  = 3 ;   // dout <= #(DELAY) mem[addr_reg] on negedge
    parameter T_HOLD = 1 ;   // #(T_HOLD) dout = 8'bx        on posedge

With a 50% duty cycle: [I, from the model source]

  clock 30 ns   posedge 0, X at 1, negedge 15, valid at 18,
                next posedge 30  ->  12 ns of valid data
  clock 10 ns   posedge 0, X at 1, negedge  5, valid at  8,
                next posedge 10  ->   2 ns of valid data

Both work. The margin differs by 6x. Below roughly a 7 ns clock period
the read would not resolve before the next posedge and every SRAM read
would sample X. [I]

This is a property of the behavioural model only. Silicon timing comes
from the Liberty file, where the read port is falling-edge triggered and
every feature-buffer read path gets half the clock period. [V]

--------------------------------------------------------------------------
3. CANONICAL THROUGHPUT, WITH ITS BOUNDARY
--------------------------------------------------------------------------

3.1 The number

  TESTBENCH-BOUNDARY PER-IMAGE SIMULATED TIME
  335,160 cycles      N=500, tb/test_top/, 2026-09-06                 [V]

  Derivation: 1,675,800,090 ns / 500 images / 10 ns = 335,160.
  The N=50 run of the same day gives 167,580,090 / 50 / 10 = 335,160 --
  identical to the nanosecond across a 10x sample size difference.
  Polling count 65,773 in both.

3.2 What that boundary includes

Per iteration of test_real_mnist_images, in order: [V, from the source]

  a. 784 x [ axi_write(AXI_ADDR, i), axi_write(AXI_RESULT, px) ]
     = 1,568 AXI writes.  Each axi_write is 1 RisingEdge + up to 20
     polling RisingEdge + 1 RisingEdge, so >= 3 cycles each.
  b. axi_write(AXI_CTRL, 1)                              -- start
  c. for cycle in range(500000):
        await RisingEdge(dut.clk)
        status = await axi_read(dut, AXI_STATUS)         -- polling
     Each iteration is 1 RisingEdge + one axi_read (>= 3 cycles).
  d. axi_read(dut, AXI_RESULT)                           -- result
  e. reset_dut(dut)                                      -- 10 cycles

Everything from (a) to (e) is inside the measured interval.

3.3 What it does NOT isolate

The design's ctrl_start -> status_done latency has NEVER been measured
directly by either harness. [V]

The `cycle=` value printed per image is the polling-loop iteration count,
not a cycle count. Observed 65,773 (N=50) and 70,997 (N=500). [V] Each
iteration advances simulation by roughly 5 cycles, so the two are
consistent with each other at 5.0 cycles/iteration: [I]

    (361,280 - 335,160) / (70,997 - 65,773) = 26,120 / 5,224 = 5.00

3.4 The number is stable, with one outlier

Three runs on the same binary (sim_build/Vtop, built 2026-09-06 12:50:56): [V]

    N=50    per-image 3,351,600 ns = 335,160 cycles, polling 65,773
    N=500   per-image 3,351,600 ns = 335,160 cycles, polling 65,773
    N=500*  per-image 3,612,800 ns = 361,280 cycles, polling 70,997

    * a run launched ~13:05 and lost -- not teed to a file, no log survives.

The two surviving runs agree to the nanosecond across a 10x sample size
difference, so the figure is NOT sample-dependent. The 7.8% outlier belongs
to the lost run alone. Its command line carried `--coverage-toggle
--coverage-toggle`, absent from both surviving runs; no mechanism connecting
toggle coverage to AXI handshake phase has been established. [G]

An earlier version of this section read "the number is not stable run to
run" and attributed the difference to sample size. That was two data points,
one of them the outlier.

Mechanism of the outlier unestablished. The arithmetic in 3.3 shows the difference is
entirely in the polling count, at a constant 5.0 cycles per poll, so it
is an AXI handshake phase effect in the testbench, not a design
difference. Both axi_write and axi_read contain `for _ in range(20)`
loops that break on ready, and the slave asserts ready as a single-cycle
pulse (x_ready <= x_valid && !x_ready), so handshake latency is
phase-dependent. [I] This has not been traced.

3.5 What would produce an isolated figure

A cycle counter incremented between the ctrl_start write and the first
observed status_done, sampled without an AXI read in the loop. That
requires either a direct hierarchical probe on u_fsm.inference_done or a
polling loop that costs exactly one cycle per iteration. Neither harness
does this.

Until it exists, no figure in this project isolates inference latency,
and none should be quoted as such.

3.6 Superseded figures

  70,989        docs/PROVENANCE.md
                Self-retracted in the same file: "wrong by 5x and is
                retracted." [V]  Does not transfer: retracted by author.

  328,650       sim/top_results.json, 2026-08-11 22:08 [V]
                Boundary: unread. Pre-SRAM design -- the file predates
                rtl/sram_models/ by 7 days. Does not transfer: different
                memory subsystem, different read latency, and the
                conv_engine/fc_layer capture-index fixes are dated after
                it.

  354,951       docs/PROVENANCE.md, attributed to cocotb
                test_inference_throughput at commit ee6f716 [V]
                No surviving run. PROVENANCE is self-retracted. Does not
                transfer: unverifiable.

  361,280       cited in DEBUG_JOURNAL D-023 as one of D-G1's figures;
                also measured today as the N=500 per-image time [V]
                Same boundary as 335,160, different sample. Does not
                supersede it -- it is the same measurement, unstable.

  444,023       sim_top/test_top.py:10, as a comment:
                "inference is ~444,023 cycles; 300k timed out before
                completion" [V]
                RETIRED HARNESS. 30 ns clock, 10 demo images, no SRAM
                model. Boundary unread. Does not transfer: different
                harness, different clock, different design.

  65,773        polling-loop iterations, not cycles. See 3.3.
  70,997        polling-loop iterations, not cycles. See 3.3.

3.7 Prior record

DEBUG_JOURNAL.md D-023, 2026-08-27, already logged this: [V]

  "a fifth figure alongside D-G1's 328,650 / 354,951 / 361,280 / 444,023
   ... The ctrl_start->done count is 65,773, identical on every image.
   Neither number has a documented measurement boundary. Unresolved."

This document resolves the boundary question for the canonical harness
and identifies 65,773 as a polling count. It does not resolve the
inference latency, which remains unmeasured.

--------------------------------------------------------------------------
4. RETIREMENT NOTICE
--------------------------------------------------------------------------

sim_top/ is retired as of 2026-09-06. Its artifacts are kept for history.

Do not cite any figure from sim_top/ without stating the harness. Its
numbers have matched project-wide greps for 444,023, 10/10 and other
figures throughout this repo's history and have been read as current.

Files in sim_top/ that will match a grep for a current-looking figure:

  test_top.py          444,023 (comment), 10/10 (docstring)
  results.xml          2026-08-11
  run5.log             82.9 MB, 2026-07-22
  conv2_dump_full.txt  1.68 MB, 2026-07-05
  pool_dump_full.txt   710 KB,  2026-07-05
  coverage.dat         1.29 MB, 2026-08-11

--------------------------------------------------------------------------
5. RESULTS OF RECORD, CANONICAL HARNESS
--------------------------------------------------------------------------

  2026-08-12   497/500   docs/evidence/regression_500_postfix_2026-08-12.log
               Mismatches [(340,5,3),(449,3,5),(460,5,9)]
               500 verdict lines present. Test reports FAIL because
               `assert correct == N_IMAGES` demands 500/500; the number to
               read is the RESULT: line. [V]
               PRE-SRAM.

  2026-08-27   no result. tb/test_top/results.xml and its copy
               docs/evidence/regression_497of500_2026-08-27.xml both
               contain 4 testcases, 4 failures, 0 passes, terminated by
               KeyboardInterrupt at 2,760 s = 25.7 of 500 images. [V]
               See FINDINGS.md 7A.1.

  2026-09-06   50/50    tb/test_top/run_50.log
               4/4 tests PASS, exit 0, 895.29 s. [V]
               FIRST POST-SRAM FUNCTIONAL RESULT.

  2026-09-06   497/500  tb/test_top/run_500.log
               Mismatches [(340,5,3),(449,3,5),(460,5,9)]
               RESULT: line 1022. 1,675,800,090 ns, 10,776 s (3.0 h).
               test_real_mnist_images reports FAIL because
               `assert correct == N_IMAGES` demands 500/500; the other
               three tests PASS, including test_distinct_patterns.

               IDENTICAL TO 2026-08-12 -- same rate, same three images,
               same predicted classes, image for image. [V]

               The memory subsystem was replaced between those two runs:
               three hand-built abstracts with no Liberty file became nine
               real OpenRAM macros with 2-cycle registered reads,
               X-on-deselect, and a falling-edge dout1. conv_engine.v and
               fc_layer.v both carry capture-index fixes forced by that
               latency change; feature_buffer.v and image_buffer.v were
               rewritten as SRAM wrappers.

               THE SRAM TRANSITION IS FUNCTIONALLY TRANSPARENT.

               Per DEBUG_JOURNAL D-016, those three misses are quantisation
               losses the fixed-point Python reference reproduces exactly,
               not RTL defects.

--------------------------------------------------------------------------
6. OPERATING NOTES
--------------------------------------------------------------------------

  - `make` in tb/test_top/ deletes results.xml at the start. Do not run a
    second test there while one is in flight. [V]
  - --coverage-toggle was passed twice in EXTRA_ARGS. Removing it changed
    throughput from 40,755 ns/s (2026-08-12, 12.3 h for 500 images) to
    198,750 ns/s (2026-09-06) -- 4.88x. [V] coverage.dat was 0 bytes in
    both cases, so the instrumentation cost was paid for nothing.
  - VERILOG_DEFINES is not passed by this Makefile, so weight_rom.v uses
    its `ifndef fallback path, relative to the cocotb working directory.
    bias_rom.v uses absolute paths. The two ROMs resolve differently and
    neither is specified by the harness. [V] Unresolved.
eqy + eqy.formal_pdk_proc installed manually to /usr/local/bin — not in repo, not in any setup script
