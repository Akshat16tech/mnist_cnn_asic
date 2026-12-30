# Design decisions

Decisions, retracted claims and known limits,
each with its evidence. Source files
cite them by ID.

Prefixes:

- `DEC-nn` a decision, the option it rejected, and why
- `REF-nn` a claim of mine that was wrong, and the evidence that showed it
- `LIM-nn` a limitation still in the design
- `W-` a signoff waiver, in docs/WAIVERS.md
- `BUG-` an RTL bug, since fixed, in rtl/top/mnist_cnn_top.v and the journal
- `S` a figure of the s2b layout, in docs/figures/FIGURES.md
- `C`, `L` a figure of the 19 ns layout, in docs/history/figures_19ns/FIGURES.md

`D-nnn` references point at `docs/journal/DEBUG_JOURNAL.md`, which keeps its own numbering.
Where a journal entry turned into a decision, the ID map below says which.

Each entry's numbers are for the run or netlist it names, and several early entries are on
the 30 ns, nine-macro design. DEC-14 to DEC-22 were written on 2026-11-24. Current numbers
are in docs/RESULTS.md.

## ID map

Earlier work used several ID schemes side by side. This table maps the old IDs to the
current ones, so old commit messages and journal entries still resolve.

| Retired ID | Now |
|---|---|
| FIX T-01 | REF-01 |
| STEP 7 DECISION (manual buffers) | REF-03 |
| D-019, D-020 (macro abstracts) | REF-04 |
| D-013 (split I/O delays) | DEC-03 |
| Option B1 (conv_engine address width) | DEC-04 |
| D-008 (fc_layer capture alignment) | DEC-06 |
| D-013-D (RSZ_CORNERS) | LIM-01 |
| defect 10 (reset tree skew) | LIM-03 |
| D-021 (GRT_ADJUSTMENT) | LIM-04 |

## Terms

| Term | Meaning here |
|---|---|
| Corner | A process, temperature and voltage point. max_ss_100C_1v60 is slow process, 100 C, 1.60 V with maximum RC; min_ff_n40C_1v95 is fast process, -40 C, 1.95 V with minimum RC |
| OCV derate, CRPR | Derate scales cell and wire delays, here 0.95 early and 1.05 late, to cover on-chip variation. CRPR removes it on the clock path that launch and capture share |
| Clock uncertainty | Margin taken off every check for jitter and anything not modelled: 0.5 ns setup, 0.25 ns hold |
| vclk_host | A virtual clock in the SDC for the host's copy of clk, delayed by the measured clock-tree insertion |
| Slew | Rise or fall time of a signal. The table of the SRAM library stops at 0.04 ns; this design targets 0.077 ns |
| Miter, UNSAT | A miter outputs 1 when two netlists differ. UNSAT means no input makes it 1, so they are equivalent |
| Canary | A fault planted in a copy, to show that a check can fail |
| Golden model | model/full_golden_model.py, the Python model with the RTL's arithmetic |

## REF-01  The RTL fanout split never happened

What I claimed. Duplicating `is_conv2_state` into two `(* keep = "true" *)`
wires split a five-way fanout tree into two low-fanout nets, and that this
cleared three setup violations at `max_ss_100C_1v60`, worst `-0.572 ns`.

What the netlist says. Source:
`43-openroad-resizertimingpostgrt/mnist_cnn_top.nl.v`.

- `is_conv2_state_addr` is a flip-flop output, `dfxtp_2 _58342_` at line 165620.
  Not the combinational comparator the RTL declares.
- `u_fsm.state[2]` has zero occurrences anywhere in the netlist.
- `is_conv2_state_bank` is dangling. Driven by `buf_2 _59663_` at line 169499,
  read by nothing. Two occurrences in the whole file: its declaration and its
  driver.
- All three `u_cbsbuf_*` take their input from `net3053` and `net3058`, both fed
  by repair buffers `fanout3053`, `fanout3054`, `fanout3055`, `fanout3059`, and
  every one of those takes `.A(u_fsm.is_conv2_state_addr)`.

`(* keep *)` kept the wire name, but synthesis merged the duplicate logic behind it. The
resizer split the fanout later: its `repair_design` pass put four buffers and two antenna
diodes on the remaining net. I have not shown what cleared the three setup violations.

Yosys EQY, run on 2026-09-07, also reports `mnist_cnn_top.conv_bank_sel_a` and
`mnist_cnn_top.u_fsm.is_conv2_state_bank` as `partitions not equivalent`.

The loss of `u_fsm.state[2]` and the change of `is_conv2_state_addr` into a flop are
probably related. I did not trace either one to the transform that caused it, so the link is
inferred.

What changed. Duplicate comparator and all three manual buffers removed.
Fanout is constrained with `set_max_fanout` and the resulting tree is reported
as evidence that it worked.

Closed 2026-09-23. Commit `4d243e7` removed the three `u_cbsbuf_*` instances
together with the eight reset buffers. `conv_bank_sel_w` now drives its three
consumers directly and the fanout is left to `set_max_fanout 16`
(the `set_max_fanout` line of `syn/constraints.sdc`) plus `repair_design`. The duplicate-comparator half of
this entry is not closed here: whether `is_conv2_state` still has a redundant cone
is settled by commit a425fd3, which exports decoded FSM outputs instead.

## REF-02  Three of four SDC exceptions matched nothing for an entire run

What I assumed. The v1 SDC's four timing exceptions were constraining the
design.

What the logs say. `canonical_v2/warning.log`, one full 75-step run:
```
[STA-0361] net 'u_rst_sync/sync_ff[0]' not found. x26
[STA-0471] no valid objects specified for -from. x52
[STA-0473] no valid objects specified for -to. x52
[STA-0472] no valid objects specified for -through x26
```
Counts from warning.log. flow.log and each of the 26 step logs repeat the same lines; added together they give 78 and 156.

Three of the four bound to zero objects, warned at every OpenROAD invocation
across all 75 steps, and nothing failed.

Why. `set_false_path -through u_rst_sync/sync_ff[0]` used a hierarchical
name destroyed by `SYNTH_HIERARCHY_MODE=flatten`. The two
`set_multicycle_path` exceptions described a path from `s1_weight` to `s3_acc`
that does not exist: `rtl/mac/mac_unit.v` has two register stages between them,
so no path both starts at one and ends at the other.

Consequence. `canonical_v2`'s `+4.909 ns` worst setup slack was measured
with those exceptions present and contributing nothing. Removing them cannot
move timing, which is how I know the number was not propped up by them.

What changed. Exceptions removed. `scripts/sdc_assert.tcl` added, defining
`assert_nonempty`, which raises a Tcl error when a collection resolves to zero
objects. Every constraint that must bind is now gated. (Later, a0fe418 moved
`assert_nonempty` into syn/constraints.sdc and deleted `scripts/sdc_assert.tcl`,
because OpenSTA's `read_sdc` leaves `[info script]` empty, so the SDC could not
find a sourced file by relative path.)

## REF-03  The resizer undid my manual buffer sizing

What I assumed. `DESIGN_REPAIR_REMOVE_BUFFERS: false` protected the eleven
hand-instantiated reset and bank-select buffers.

What the DEF says. `canonical_v6_rszcorners`,
`53-odb-cellfrequencytables`. Ten of twelve were re-sized:

| Instance | Intended | After P&R |
|---|---|---|
| `u_rstbuf_conv` | `buf_16` | `buf_8` |
| `u_cbsbuf_a` | `buf_16` | `buf_1` |
| `u_rstbuf_featbuf` | `buf_4` | `buf_1` |
| `u_rstbuf_imgbuf` | `buf_4` | `buf_1` |
| `u_rstbuf_pooltot` | `buf_4` | `buf_1` |

`clkbuf_*` cells also appeared on the reset nets for axi, bload and maxpool.
`u_rstbuf_conv` was the one deliberately sized up for the heaviest fanout and
ended weaker than `u_rstbuf_axi`, which became `clkbuf_16`.

Why. The flag only prevents deletion; the resizer can still change the size of a cell. `RSZ_DONT_TOUCH_LIST` was
`null` in all 28 runs on disk until 2026-09-06, so the instances were
unprotected in every run that exists.

The reset domains stayed split, but the resizer changed the size of 10 of the 12 buffers.

What changed. The buffers are gone (see REF-01). Fanout is handled by
constraint, which is where it belonged.

Closed 2026-09-23. Commit `4d243e7` deleted every hand-instantiated buffer
from `rtl/top/mnist_cnn_top.v`. Three counts in this entry did not agree, so for
the record: the DEF above came from a run whose RTL held twelve buffers, including
`u_rstbuf_featbuf`, which no longer exists; HEAD held eleven at the time of
removal; and `RSZ_DONT_TOUCH_LIST` listed ten of those eleven, with
`u_rstbuf_imgbuf` never protected at all. The list is now empty and the RTL
instantiates no standard cells.

## REF-04  Timing and area of the canonical runs used wrong macro views

What I assumed. Timing and area from the canonical run line applied to this
design.

What was wrong. Its three macros were hand-generated LEF and GDS abstracts.
Measured against the real sky130 SRAM they understated macro area by 7.25x.
`canonical_v2` also ran with `EXTRA_LIBS: None`, so roughly 23 KB of
memory contributed no timing arcs at all.

Consequence. `canonical_v2`'s `+4.909 ns` worst setup slack was measured on
a design where the memories were invisible to STA. That number cannot support a
clock period, an area figure, or a utilization claim.

What changed. The entire run line is retired. No number from it is quoted
as a result. `baseline_v3b` was the first run on real macro views, and it reports
setup WNS `-0.535` and hold WNS `-0.160` at `max_ss`, which is what the design
did.

## REF-05  The 99.02% INT8 accuracy described weights that no longer exist

What I claimed. The INT8 model scores 99.02% on the 10,000-image MNIST test
set (the accuracy report generated 2026-07-27).

Commit e78f847 changed the weights on 2026-08-05, and the report was not regenerated. I
measured the current weights on 2026-09-24 with the golden model, which matches the RTL bit
for bit. It scores 9,903 of 10,000, 99.03 %, with 97 misses; the same images picked the epoch (LIM-25).
The first 500 images reproduce the RTL regression exactly (497, misses
340, 449, 460). The FP32 figure was re-measured on 2026-10-28 without running
model/quantize.py, which rewrites the weight files: 9,903/10,000, 99.03 % (LIM-25), the same as INT8
(docs/evidence/accuracy_fp32_10k_2026-10-28).

Evidence: docs/evidence/accuracy_int8_10k_2026-09-24/summary.txt. The old report
is docs/history/accuracy_report_2026-07-27.txt.

## Decisions, short form

| Decision | Chosen | Rejected, and why | Outcome | Where |
|---|---|---|---|---|
| Clock period | 15.5 ns | 15.25 ns: one run, setup +0.4476 ns at max_ss before any ECO, no signoff | setup +0.7534 ns at max_ss, zero at 14.7466 ns | DEC-20 |
| Cold-slow corner | Operation at -40 C and 1.60 V is not claimed: setup closes at 16.6 ns, and hold is -0.2849 ns with the host latency of the SDC | buffer ECO: closes 3 of 6 launch registers | setup reaches 0 at 16.5869 ns | DEC-21 |
| Host I/O model | split min and max delays on vclk_host, latency measured on the tree | moving the what-if host model into the SDC of record while frozen | all 108 what-if slacks positive, output hold 0.1588 ns | DEC-03, DEC-17 |
| SRAM read on the half cycle | kept, no deliberate clock skew | skewing the SRAM clock | sram2reg 1.8718 ns at 15.5 ns, limit 11.7564 ns | D-065, period_sweep_s2b_2026-11-19 |
| Floorplan | 11 SRAMs in a ring, 10 um halo | 3 x 4 grid: hold failed at 1,900 um, no placement at 1,650 um | max-cap 0 at 9 corners, 16.4 % standard-cell utilization | DEC-22 |
| Clock pin over the CTS root | not adopted | moving clk to slot 43: root net 2,010 to 1,001 um but mean flop clock arrival moved at most 0.0106 ns, one new max-cap pin | pin order kept | D-074 |
| CTS settings for SRAM clock leaves | p90 settings kept | CTS_CORNERS ss only: hold at max_ss fell to +0.0423 ns; cluster diameter 50: 6 max-fanout pins and 0.7773 ns SRAM clock slew | clock tree unchanged | D-076 |
| GRT hold margin | 0.15 | in 19 ns runs, 0.1 failed hold at ff after the antenna ECO and 0.2 kept 871 more hold cells | 2,810 hold cells on s2b | D-077 |
| Layout of record | s2b | The layout before the address-slew fixes left them open; the layout after the first fix left 121 address pins on the next list (band 0.070 ns), some still over the 0.077 ns target | 0 of 220 address pins over 0.077 ns, worst 0.0689 ns | eco_chain_s2b_2026-11-17, WAIVERS W-SLEW |
| Hand ECO on the cold path | none adopted | eco_a22o made the path slower (-1.1431 ns); eco_sized left it at -0.7532 ns | both checked by LVS and equivalence, kept as method | eco_method_s2b_2026-11-18 |

## DEC-01  Clock period, 30 ns (superseded: 19 ns on 2026-10-08, then 15.5 ns in DEC-20)

Superseded 2026-10-08. The signoff period is 19 ns, chosen from the period sweep at 18, 19 and 20 ns (docs/evidence/period_sweep_2026-10-08) and signed off on p63_19ns_eco (docs/evidence/signoff_audit_2026-10-13). The text below is the 30 ns decision as it was made on so_ef854d9_eco2.

Derived from the final database's own paths at all nine corners, not inherited.
Database: `so_ef854d9_eco2/final`, standalone OpenSTA with the min, nom and max SPEF.
Evidence: `docs/evidence/clock_period_eco2_2026-09-30/min_period_table.txt`; the
`report_clock_min_period` column of
`docs/evidence/signoff_checks_eco2_2026-09-30/packB/clock_period.txt` gives the
same nine values.

Method (half-cycle aware). A same-edge path meets down to T minus its setup
slack. The SRAM read port launches on the falling edge, so an SRAM-to-register
path gets half a cycle and meets down to T minus twice its slack. At each corner
the minimum period is the larger of the two. OpenSTA's `report_clock_min_period`
covers the same-edge register paths; at all nine corners it agrees with 30 ns
minus the worst rise-to-rise slack within 0.007 ns.

Smallest period at which every register and macro path meets setup, clock
uncertainty and OCV derate included (ns):

| RC corner | ss_100C_1v60 | tt_025C_1v80 | ff_n40C_1v95 |
|---|---|---|---|
| min | 27.51 | 14.45 | 9.18 |
| nom | 28.02 | 14.76 | 9.37 |
| max | 28.55 | 15.08 | 9.58 |

The limit is max_ss at 28.55 ns (35.03 MHz). At 30 ns the worst setup slack
there is `1.446 ns`, 4.8 percent of the period.

Limiting path (max_ss, `paths_max_ss.log.txt`): `u_conv.chan_cnt[2]`
(`_42633_`) to `conv_img_rd_addr_w[10]` (`_42816_`), the image read address,
from `rtl/conv/conv_engine.v` line 330:
img_rd_addr <= img_base_addr + (chan_cnt + 4'd1) * chan_stride + win_offset(4'd0, plane_width);
A multiply of the channel counter by `chan_stride` and a three-term add in one
cycle: 66 cells, `27.698 ns` from clock pin to D. Buffers account for 28 of the
cells and `11.196 ns` (40.4 percent); the rest is 38 logic cells, `15.770 ns`.
The two flops are 91 um apart, so the buffers come from fanout and load, not
wire length.

SRAM read paths do not limit. Worst half-cycle path at max_ss:
`u_feat_buf.g_sram[3]` `dout1[4]` to `u_feat_buf.raw_data[4]` (`_41441_`),
`7.946 ns` of a `14.419 ns` window, slack `6.473 ns`. Of that, `4.897 ns` is a
chain of 20 wire buffers: the macro's origin is at (80.50, 1670.08) um and the
first bank mux cell `_20439_` (mux4_2) at (830.30, 554.88) um. Half-cycle paths
would set the limit only below 17.06 ns at max_ss and 9.59 to 9.89 ns at tt.
Paths to and from ports, with the SDC's fixed IO delays, limit at 15.03 ns at
max_ss and set the minimum only at min_ff (9.187 against 9.180 ns).

SRAM model. The SRAM Liberty exists only at TT (LIM-01), so every corner
times the macro with TT data. At the 28.55 ns limit the max_ss half-cycle path
still has `5.748 ns` of slack. Sensitivity bounds are in LIM-01.

Earlier derivations. 15.49 ns at nom_tt from the half-cycle SRAM path on an
older run (`44-openroad-stamidpnr-3/max.rpt`), recorded in d445d65; 15.09 ns at
max_tt and 28.33 ns at max_ss (standalone OpenSTA, WNS +1.667 ns) on
`so_9cb842f_eco2`, recorded in 3994d24. They differ from the final numbers
because 34613b1 widened the OCV derate from data-path cell delays to all delays
(clock and data, cell and net, 5 percent each way) and the eco2 ECO re-routed
nets; the two effects were not measured separately.

Rejected alternative. 32 ns, tested as `sweep_32ns`. Not adopted because the
run never finished: no `final/metrics.json`, and the log stops mid detailed-route
at 70 percent with 9,060 violations.

Not measured. A period below 30 ns. Removing the multiply from line 330, for
example by adding `chan_stride` once per channel, is the candidate change for a
shorter period; its effect has not been synthesised or timed.

Done later. conv_engine now keeps `chan_cnt * chan_stride` and `chan_cnt * 9` as
running sums (`off_img`, `off_rom`), checked against the multiply form in every
cycle that uses them, in simulation under `ADDR_SHADOW`. The 19 ns signoff is on that RTL.

## DEC-02  Weight storage

*Status: closed 2026-09-26.*

The arithmetic. `sky130_sram_1kbyte_1rw1r_8x1024_8` is `SIZE 455.3 BY
446.46`, so `0.20325 mm^2` per kilobyte.

| Option | Macros | Macro area | Verdict |
|---|---|---|---|
| Resident in SRAM | 9 + 15 = 24 | 4.879 mm^2 | Impossible. Core is 4.580 mm^2, die is 4.840 mm^2. The macros do not fit before a single standard cell is placed. |
| Standard-cell ROM | 9 | 1.829 mm^2 | What the design had. 272,625 um^2 combinational, about 40,000 nand2 equivalents of ROM, and detailed routing that never completed. |
| Ping-pong cache | 9 + 2 = 11 | 2.236 mm^2 | Chosen. |

Why the cache works. Conv1 needs 4 filters x 1 channel x 9 taps = 36 bytes.
Conv2 needs 4 x 8 x 9 = 288. FC1 reads exactly 400 weights per neuron,
sequentially. FC2 reads 32. The largest working set anywhere in the network is
400 bytes. The old design paid 14 KB of storage to hold a 400-byte window.

Second-order effect. A 1 KB SRAM has the same read latency as
`feature_buffer`. Once weights and activations match, `conv_engine`'s 38-cycle
PRELOAD has no purpose and is deleted rather than ported. Weights and
activations stream in lockstep straight into the MAC.

Status 2026-09-24: deferred. Floorplan and routing experiments now run first,
on the current nine-macro design, and this decision waits for their evidence. Two
measurements changed the case. Synthesized alone, the weight ROM is 9,510 cells and
56,803 um2 (docs/evidence/rom_standalone_2026-09-24/summary.txt). Each sky130_sram_1kbyte_1rw1r_8x1024_8 macro is
455.3 x 446.46 um, 203,273 um2 (its LEF), so two more macros add 406,546 um2,
or about 350,000 um2 net of the ROM, and raise bare macro coverage of the 2,200 x 2,200 um die from 37.8%
to 46.2%, which is the confound docs/history/FINDINGS.md could not separate from macro count.
FC1's 12,800 weight bytes are also 13 refills of a 1 KB bank, so a two-bank
ping-pong has to refill mid-layer. Still to measure before deciding: cycles per
AXI-Lite write, whether each weight is read exactly once per image, the loader's
own cell cost, and an FC1-only variant (FC1's 12,800 of the 14,344 bytes moved out
of the ROM, the conv weights left in it), which on its own decides most of the
tradeoff.
The 272,625 um2 in the table above is labelled combinational; the current netlist's combinational area is 267,224 um2 against 56,803 um2 for the ROM alone, so that figure most likely counted all combinational logic in the design.

Closed 2026-09-26. Weights moved out of logic into two `sky130_sram_1kbyte_1rw1r_8x1024_8`
macros on branch `weights-sram` (50b73ae onward), so the design has 11 macros. The host streams
all 14,344 weight bytes over AXI-Lite for every image, four bytes per 32-bit write at address
0x4, into a 2,048-byte circular window over the absolute weight address, with bank = address
bit 10. The loader writes a byte only when it lies within 2,048 of the lowest address still
needed, and the controller holds conv until the 1,224 conv bytes are in and each FC neuron until
its last weight is in. Measured at die 2,600 and density 40
(docs/evidence/weights_sram_2026-09-26/summary.txt, generated from the run files by
make_summary.py):

| | 9 macros, ROM in logic | 11 macros, weights in SRAM | Change |
|---|---|---|---|
| Synthesis instances | 30,056 | 22,164 | -26.3% |
| Synthesis area | 320,835.21 um2 | 241,849.45 um2 | -24.6% |
| Post-CTS standard cells | 95,483 | 79,302 | -16.9% |
| Post-CTS standard-cell area | 431,071 um2 | 307,985 um2 | -28.6% |
| GRT demand, 5-iteration probe | 946,802 | 198,214 | -79.1% |
| GRT overflow | 7,955 | 0 | |
| GRT wirelength | 7,794,833 um | 1,868,244 um | -76.0% |
| Nets over 1,300 um | 81, 4.63% of demand | 52, 7.44% of demand | -35.8% |

The long-net share rose because total demand fell by four fifths while 52 long nets remained,
so I go by the count. The full global route on the 11-macro floorplan has
0 overflow, setup worst slack 11.5509 ns and hold worst slack 0.104368 ns after the post-CTS
resizer, at tt only.

I measured both orientations of the weight banks. FN, with the read-port pins
toward the core, and N synthesize the same netlist and differ by 315 demand units (0.16%) and
tens of picoseconds of slack. The worst weight SRAM dout1 path on FN has 13.3812 ns of slack
against a 15 ns half cycle. FN stays.

The cost is time. Per image the controller waits 10,237 clocks above its no-wait floor for
weights (LOAD 2,144, FC 8,136), and the capture flop after the SRAM adds one clock to each of
the 5,224 channel preloads. That is 15,461 clocks; image 0 takes 68,866 polls against 65,773 on
master, which is 15,465 clocks at 5 per poll.

Two statements earlier in this entry were wrong, and they stay above for the record. PRELOAD
was not deleted: conv reads each conv1 weight 676 times and each conv2 weight 121 times per
image through one 8-bit port (docs/evidence/weight_reads_2026-09-25/summary.txt), so the engine
still buffers 36 weights per channel, and its capture windows moved one clock later for the
SRAM capture flop. The scheme is also not a two-bank ping-pong refilled per layer. FC1's 12,800
bytes would be 13 refills of a 1 KB bank, so the two banks form the 2,048-byte window described
above.

Both engines have unit tests on the new interfaces against the real buffers: tb/test_fc 4/4
(c6aba7f) and tb/test_conv 5/5 (4128902). See DEC-10.

Result 2026-09-26. On the final RTL (1316691) the 500-image regression scores 497/500 with the
same misses (340, 449 and 460) and agrees with the Python INT8 model on all 500 images
(docs/evidence/weights_sram_exit_2026-09-26/summary.txt). The first 500-image run, on 50b73ae, gave the
same result but logged 1,501 SRAM warnings for a same-cycle write and read of one word:
weight_buffer read both banks every cycle, and the loader's writes at offset 0 met the idle read
address. Master's 500-image run logged none. Each bank now deselects its read port in the one cycle
it writes the word being read. The buffer test shows 2 warnings before that change and 0 after, and
the two 500-image runs match image for image in digit and cycle count, so the fix costs no clocks. A
loader stall on the same condition was rejected because it deadlocks at reset, when the idle read
address and the first byte are both 0.

Resynthesis reproduces every netlist bit for bit, but removing a simulation-only dangling if and stale comments in conv_engine.v and fc_layer.v
(02fdd24) moved the netlist from 22,164 to 22,661 cells, so cell counts cannot attribute an RTL change
smaller than that. One comment line added to each RTL file moved the s2b netlist from 17,316 to 17,251 cells (resynth_line_shift_s2b_2026-12-16). The final netlist (027c3a48, 22,929 cells, 11 SRAM) replaces a44935c1; the floorplan
numbers above were measured on a44935c1.

Closure numbers (2026-09-27). Decision: stream the weights. The host streams all 14,344 weight bytes (3,586 AXI writes) per image into a 2 KB window over two sky130_sram_1kbyte_1rw1r_8x1024_8 banks (weight_buffer.v); weight_rom.v is out of rtl/ and the flow file list (kept only as history under docs/history/). Macro count 9 to 11. Measured before (9 macros, netlist cb9a875a, run p18_synth_2d81b63) and after (11 macros, netlist 027c3a48, run p3_die2200_877d835):

- Cell instances 30,056 to 22,929 (-7,127, -23.71%); cell area 320,835.21 to 249,424.22 um2 (-71,410.99 um2, -22.26%), Yosys synthesis metrics.
- Total GRT demand on the 2,200 um die 878,271 to 183,820 (-79.1%), and overflow to 0 at die 2,200, 2,300 and 2,400 (D-030 experiment 3, docs/evidence/floorplan_2026-09-26/src/sweep5_chain.log).
- Mean demand per 50 um bin on the 2,600 um die 70.6 to 22.8 (-67.7%), routed nets 34,025 to 24,797 (docs/evidence/floorplan_2026-09-26/guide_density_9_vs_11_macros_die2600.json).
- Long nets on the 2,600 um die: spanning > 1300 um, 81 nets = 4.63% of demand before, 52 nets = 7.44% after (docs/evidence/dec02_closure_2026-09-27/). On the routed 2,200 um winner, nets over 1,100 um are 6.75% (docs/evidence/phase_gate_2026-09-26/gate_p3_output.txt).
- Regression 497/500 with the same misses (340, 449, 460) and 500/500 agreement with the reference (docs/evidence/weights_sram_exit_2026-09-26/summary.txt).
- Cost: 350,625 clocks per image against 335,160 with weights in logic (+15,465, +4.61%); the weight writes overlap compute (docs/evidence/cycles_per_image_2026-09-27/summary.txt).

![Global-route overflow against die size with 9 and with 11 SRAMs](figures/03_floorplan/08_fig_die_sweep_history.png)

![Routing demand on the 2,600 um die with 9 and with 11 macros](evidence/floorplan_2026-09-26/guide_density_9_vs_11_macros_die2600.png)

The 38-cycle PRELOAD state stays: the reason given above for deleting it (weights and activations arriving with the same latency) was measured false, since conv reads 36 weights per channel per output position through one 8-bit port (docs/evidence/weight_reads_2026-09-25/summary.txt). This is the RTL change driven by PD data: the ROM logic, not the placement, was the routing root cause (D-030).

The long-net share rises from 4.63% to 7.44% because total demand fell faster than long-net demand. In absolute terms, demand on nets spanning > 1300 um fell from 43,921 to 14,762 (-66.39%) and those nets from 81 to 52 (docs/evidence/dec02_closure_2026-09-27/).

Still open. Standard cells fill
7.3% of the core outside the macros at die 2,600. The die was sized for a design that no longer
exists, so the 11-macro floorplan gets its own sweep, and LIM-06 stays open until it has one. At
global routing 218 nets violate antenna rules, with no repair step run yet.

## DEC-03  I/O delays, split min and max

A single `set_input_delay 2.0` served both setup and hold, which
over-constrained one and under-constrained the other.

- `-max 6.0` is 20 percent of the 30 ns period (31.6 percent of 19 ns and 38.7 percent of the 15.5 ns signoff period; the value was kept), a conventional budget for an
  off-chip or cross-block master. The old flat 2.0 implicitly claimed the master
  consumed 6.7 percent of the cycle, which nothing justified.
- `-min 0.3` was set as the minimum clock-to-Q of a synchronous master in this PDK. The
  host model gives 0.2337 ns at min_ff (io_budget_host_s2b_2026-11-17/sdc/min_ff_n40C_1v95.sdc:25),
  0.0663 ns less, which the +0.5586 ns of input hold slack there covers
  (vclk_host_s2b_2026-11-17/record/min_ff_n40C_1v95.log:7). The
  old 2.0 was about 1.7 ns more generous to hold than any real master and was
  masking a genuine I/O hold problem.

This was expected to make reported hold worse, and did. The 55 violations in
`canonical_v4_restore` had been measured against an input delay no master would
honour.

## DEC-04  One conv engine serves both conv layers

`img_base_addr`, `chan_stride`, `img_rd_addr` widened from 10 to 13 bits so the
same engine can read `feature_buffer` for conv2 and `image_buffer` for
conv1. `plane_width` became a runtime input, replacing a compile-time
`IMG_WIDTH` parameter that was hardcoded to 28 and therefore wrong for conv2's
13x13 feature map. `bank_sel` added so one read interface can target either
buffer.

Rejected alternative. Two conv engine instances. Rejected on area: a second one would add
about 69,036 um2, 46.3 % of the logic (area_hier_s2b_2026-12-20), and conv1 and conv2 never
run at the same time.

## DEC-05  fc_layer owns its activation addressing

`fc_layer` previously had no way to step through the input vector. It relied on
the FSM holding a single static `act_rd_addr` for the whole computation, so
every MAC cycle read the same activation value. Confirmed by trace.

In `fc_layer`, `req_cnt` drives `act_rd_en`, `act_rd_addr` and `rom_addr`, so the weight
and activation addresses step together. `conv_engine` already did this for
`image_buffer`.
The FSM sets `act_rd_bank` once per layer.

## DEC-06  Latency alignment in fc_layer

Now: `weight_buffer` and `feature_buffer` each register the address, read the
SRAM and capture the output, so weight and activation for index i arrive in the
same cycle, two `req_cnt` steps after index i is issued. No pad stage is needed.

When the weights were a ROM in logic, `weight_rom` took 2 cycles and
`feature_buffer` 1, and two pad flops (`rom_data_d1`, `act_in_d1`) matched them.
Two off-by-one errors in that version were fixed together because they interact.
The capture condition was `req_cnt >= 1`, one cycle before index 0's weight
reached the capture, so the first `mac_valid` multiplied stale bus data. The loop end
was `req_cnt == input_len`, one cycle early, so the final tap was never
captured. Fixing only one drops a different tap.

## DEC-07  Pooling output source

`pool_out_0_w` was driven by a `max_pool` module whose `acc_in_1` through
`acc_in_3` were hardwired to zero. It never reduced four samples. It
relu-clipped whichever single sample happened to be on the bus when the valid
pulse fired.

The inline 4-way max accumulator `mp_acc_r` was computing the correct running
max and nothing consumed it. The pooled byte now comes from `mp_acc_r`, clipped
into `pool_out_captured_r` on the fourth sample, and the `max_pool` instance is
deleted.

The read addresses that feed it were fixed separately. The old sequential
`pool_rd_cnt` scheme sent four different channels
at the same pixel into the max.

## DEC-08  One shared requantization scheme

All of conv1, conv2 and fc1 use `requant_relu_clip(acc, MULT)`: sign-extend to
64 bits, multiply by an 18-bit constant, arithmetic shift right 23, clamp to
`[0, 127]`. FC2 is not requantized; argmax runs on the raw INT32 accumulator.

Constants derive from `round(2**23 * w_scale * in_scale / act_scale)`:

| Layer | MULT | weight_scale | bias_scale |
|---|---|---|---|
| conv1 | 27743 | 0.00613928 | 0.00013639 |
| conv2 | 25890 | 0.00663118 | 0.00027348 |
| fc1 | 11882 | 0.00430882 | 0.00038180 |
| fc2 | none | 0.00388438 | 0.00104701 |

`bias_scale / weight_scale` recovers the input activation scale per layer.
conv1 gives 0.022216, matching `FIXED_INPUT_SCALE = 0.02221643`.

Implementation. Since 9e93084 there is one requantizer for all five writes
(four conv lanes, then fc1); they never fall in the same cycle. It is one 32 x 19
signed multiply into 55 bits, in three register stages, and bits [54:23] equal the
64-bit form above. The 64-bit function stays only as the simulation reference
under `ADDR_SHADOW`, compared on every write.

Superseded. An earlier per-layer shift-based scheme (`requant_relu()`,
driven by a `requant_shift` port and an `out_relu` output) computed a value
every cycle that nothing downstream read. Confirmed by a full `rtl/` grep and a
clean iverilog elaboration after removal.

## DEC-09  FSM state encoding stays with Yosys (one-hot)

Yosys re-encodes six state registers to one-hot: u_fsm.state, u_fsm.sub,
u_conv.state, u_conv.num_channels_r, u_fc.state and pool_total. I pinned them to
their RTL encoding with `(* fsm_encoding = "none" *)` in a5cf9bd, hoping
equivalence checking could then pair the state registers by name. The kill rule,
written before the run: more than 1% more cells, or any loss of worst slack, and
the pin comes out.

An A/B against 482dc8d, synthesized the same way: the pin cost 601 cells (+2.0%)
and 8,328 um2 (+2.6%), and post-repair setup WNS at TT fell from +13.27 ns to
+11.12 ns (unplaced, no wire RC). Both halves of the rule fired, so the pin was
reverted in 8d0ed0f. The rejected alternative was keeping it for formal
convenience; LIM-05 describes how equivalence checking is handled without it.

No test puts the one-hot netlist in an illegal code, so recovery from one without a
reset is not shown (docs/VERIFICATION.md).

Evidence: docs/evidence/fsm_encoding_ab_2026-09-23.txt.

Branch onehot_fsm (02b3057, 2026-08-11) hand-coded one-hot states in fsm_controller.v and mnist_cnn_top.v to shorten the state-decode chain that fanned out to 1,226 loads. Yosys already re-encodes these states to one-hot and repair_design buffers that fanout, so the branch was deleted; it is kept as tag archive/onehot_fsm.

Branch wip/onehot-fsm-0813 (4e47988) was the same idea, recovered from a stash on 2026-09-22 on base a246d75 and touching only fsm_controller.v. Deleted for the same reason; kept as tag archive/wip-onehot-fsm-0813.

## DEC-10  Two engine unit tests, retired and rewritten

test_conv drives conv_engine.act_in, a port gone since e753a3f (2026-07-08).
test_fc drives fc_layer.requant_shift, gone since 8486b3e (2026-08-01). Both
failed in reset_dut before checking anything, and broken Makefiles hid that for
weeks. They moved to docs/history/stale_tb_2026-09/ in 927f2a0.

Rejected: rewriting them now. The weights move from the ROM port into SRAM next,
and conv's preload state goes with it, so tests written today would target ports
that are about to disappear. The engines stay covered by the 500-image regression,
the per-layer match against the golden model and gate-level simulation. New
engine unit tests are part of the testbench update for the SRAM-weights change.
Every tb/* now runs after any RTL or testbench change, and a testbench that prints
no result counts as a failure.

Closed 2026-09-26. Both engines have unit tests again, on the SRAM-weight interfaces and
against the real SRAM buffers. tb/test_fc (c6aba7f) checks FC1 at
base 1224 with 400 taps, FC2 at base 14024 with 32, a neuron that crosses absolute address 2048,
and two neurons back to back: 4/4, 413 clocks for 400 taps. tb/test_conv (4128902) checks conv1
at the first and last positions, conv2 over 8 channels at the first position and with filter
bases 936 to 1152 that cross into weight bank 1, and conv2 then conv1 back to back: 5/5, 60
clocks per conv1 start and 438 per conv2 start. Every accumulator matches bias plus the signed
dot product computed in Python.

## DEC-11  Netlist identity lives beside the ledger, not in it

The ledger has no column for the netlist sha256, and its rows are never edited,
so adding one would rewrite every row. Each synthesis run instead adds one row to
analysis/ledgers/netlist_sha256.csv (run, netlist path, sha256, RTL commit), keyed by
the ledger's run names (86153de). Its first rows show the A/B baseline and the
current netlist are bit-identical (cb9a875a...), so synthesis of this design is
deterministic.

## DEC-12  Floorplan: macros placed by hand, perimeter layout as the control (superseded by DEC-22)

The die is 2,200 x 2,200 um with the core from 30 to 2,170 um. The nine SRAM macros
(455.3 x 446.46 um each) are placed at fixed coordinates, not by the automatic macro
placer, so every run starts from the same macro layout and any change to it is a
deliberate, measured factor. From the baseline on, the coordinates move from
macro_placement_v2.cfg into the MACROS variable, unchanged (the .cfg left the tree in
92d78c5 and is in git history).

The control layout is a perimeter: three feature banks along the bottom, three along
the top, two stacked on the left, and the image buffer on the right edge. Standard
cells fill x 486 to 1,714 and y 479 to 1,722. Channels between row macros are 150 um.
The left column has three gaps: 62.18 um from bank 0 to bank 6, 62.18 um from bank 6
to bank 7, and 225.38 um from bank 7 to bank 3 (floorplan_analysis_2026-09-25/pin_map.txt).
Each 62.18 um gap leaves about 22 um for cells after two 20 um halos; the even-spacing
sweep point measures whether those two slots add congestion. With CORE_AREA 30.36
32.64 2169.82 2170.56 (9f1c176), the macros sit 0 to 2.34 um inside the core edges they
face and the image buffer 0.56 um from the right edge, all on the 2.72 um row grid
(docs/evidence/core_top_row_2026-09-25.txt).

Each macro writes through port 0, whose pins (din0, dout0, wmask0, part of addr0) sit
on its bottom and left edges, and reads through port 1, whose pins (dout1, part of
addr1, csb1, clk1) sit on its top and right edges. With every macro in N, the three
top-row banks and the image buffer put their read ports on the side away from the
core logic.

Measured on the LEF, port 0 has 20 signal pins on the bottom edge and 10 on the left,
and port 1 has 11 on the top and 9 on the right. All nine macros connect 42 of their
50 signal pins; only dout0 is left open. Both ports are live, so each macro has
connected pins on all four sides and no orientation turns them all toward the core
logic (pin_map.txt).

Sweep factors, revised 2026-09-25 to ten runs on netlist cb9a875a: a control rerun
of the perimeter layout at HEAD; placement density 55 and 40 against 62; even
spacing of the left column; a 2,600 um die with the macros inset 100 um; an IO pin
order file that keeps each AXI bus together; and the remaining arrangement points,
with banks clustered by dataflow near the pooling logic. Orientation is no longer a
factor: flipping a top-row bank to FS turns its 11 read pins toward the logic and
its 20 write pins toward the die edge, so it trades one port for the other (pin_map.txt). Each
point runs to OpenROAD.ResizerTimingPostCTS, then the 5-iteration GRT probe and
scripts/report/congestion_split.py. The points come from the baseline split: 11,555 of the
35,759 overflow sits over macros, 10,660 of it over the image buffer and banks 6
and 7 (overflow_bands.txt), and 49 of the 90 IO pins sit behind a macro, with
s_wdata and s_rdata each spread over all four edges (pin_map.txt). Kill signal: if
density 40 still leaves more than 10,000 overflow outside the macro footprints (24,204
at the baseline), the next suspect is the
high-fanout nets. The "weight banks by the MACs" arrangement is dropped: those
macros do not exist while DEC-02 is deferred (cd84b51).

Rejected: letting the macro placer choose positions for the control run. It would
tie macro positions to the netlist and hide the one variable the sweep is built to
measure.

## DEC-13  AXI4-Lite write and read channels handled independently

The slave from the 19 ns signoff only completed a write when the address and the
data arrived in the same cycle, did not hold a new write back while the previous
response was still waiting for BREADY, and could accept a new read while the last
one was still on the R channel. A master that drives the channels as AXI allows
would break all three.

Now the AW and W channels each have a holding register, so either can arrive
first; a write commits only when the B channel is free; and ARREADY stays low while
RVALID is high. The weight-port stall still holds off writes to 0x4 while the
loader is full. Commit d06d506.

Checks: four new tests in tb/test_axi (AW before W, W before AW, a second write
waiting for B, a read held off while R is pending) fail on the old RTL and pass on
the new; test_axi 8/8; all 50 test_top images match the golden digit before and
after. Synthesis: 2,753 flip-flops (+38) and 196,651 um2 (+0.58 %).

Rejected: documenting the same-cycle rule as a host requirement. The testbenches
drive address and data together, which is why nothing failed, but a standard AXI
master or interconnect is free not to, and the port would hang.

The layout of record, p119_final_t1550_s2b, has the new slave. The earlier 19 ns layout
(tag signoff-19ns-2026-10-15) has the old one.

Code: `rtl/axi/axi_lite_slave.v`, tests in `tb/test_axi/test_axi.py`.

## REF-06  Gate-level runs labelled zero-delay were unit-delay

`tb/test_top/Makefile.gls` line 7 compiles the cell models with
`-DFUNCTIONAL -DUNIT_DELAY=#1`, so every gate-level run I called zero-delay ran
with one time unit (#1) of delay on every cell. Affected labels:
gls500_19ns_2026-10-12, accuracy_table_19ns_2026-10-12 and
power_activity_19ns_2026-10-08. With `FUNCTIONAL` the models carry no timing
checks, so the digit results stand. The switching activity in the power run was
recorded under unit delay, and RESULTS now says so. Corrected in
analysis/ledgers/evidence_ledger.csv (row of 2026-10-21) and in docs/RESULTS.md; those
three evidence folders keep their original text because each has a MANIFEST.sha256 over its files.

## DEC-14  Layout, RTL and SDC of record are frozen

The layout of record is p119_final_t1550_s2b at 15.5 ns, tag `signoff-15p5ns-s2b`.
The synthesis netlist is sha16 a0bf2e0802fbd65d, the final netlist 23871c2910780f15
and the GDS 1fcb24d6a591cd39 (drc_record_s2b_2026-11-20/EXTERNAL.txt:3). That layout, the
RTL it was built from and the two SDC files (syn/constraints_t1550.sdc,
syn/constraints_pnr_t1550.sdc) do not change in this version. The RTL tree of record is 568846fc4e874b8c, the same at both signoff tags. HEAD has tree 068e4c166492f331, which differs only in the comments of rtl/mac/mac_array.v (3fd221f) and in the file mode of rtl/README.md (bb728eb). The RTL and the two SDC files get no more edits in this version, comments included. Tool runs that only read the layout are still allowed.

Testbenches, CI, scripts and documents can still change. So can what-if analyses kept in
their own files, such as a separate SDC, an ECO tried in memory or a copy of a netlist. New
layouts wait for the next version, with any change to the floorplan, CTS, hold repair or
fill. RTL changes wait too: clock gating, host-interface guards and DFT.

Rejected: keep moving the layout while the analyses ran. Every analysis on s2b would
have needed redoing after each run, and reviews of older layouts were already quoting
numbers that no longer applied.

## DEC-15  No tape-out in this version

This version is a signed-off block with no pad ring, seal ring, metal fill or Caravel
wrapper, and it has not been through a shuttle precheck. The README lists these as limits.

Rejected: a Caravel shuttle now. It needs the wrapper, top-level STA, fill, density
and the precheck, and all of them change the layout (DEC-14).

## DEC-16  Performance, energy and area of record

At 15.5 ns one image takes 347,627 clocks: 5.3882 ms, 185.6 images per second. Energy
is 221.77 uJ per image at nom_tt from switching activity, 41.159 mW average, on a
4.2902 mm2 die (comparison_openspike_2026-11-21, activity_power_s2b_2026-11-18). The
period comes from timing (DEC-20); there was no throughput target.

## DEC-17  The SDC of record does not take the what-if fixes

Several what-if SDCs were run on s2b: a host model with its own I/O delays per corner,
the vclk_host latency measured on the s2b tree (0.9259 and 3.3646 ns against 0.9155 and
3.2996 ns in the SDC), 45 and 55 % clock duty, a cold host model, and set_max_capacitance
0.2. All 108 slacks of the host and duty run are positive, with worst setup and hold
equal to the 9-corner record (sta_host_duty_s2b_2026-11-19, port_limits_whatif_s2b_2026-11-20).

None of them goes into the SDC of record while the layout is frozen (DEC-14). The next
place-and-route run starts from the corrected SDC.

## DEC-18  Board-level assumptions

The host drives clk and rst and talks AXI4-Lite on the same clock. The design has one
clock domain and no CDC; the SDC models the host as vclk_host, a copy of clk with the
measured clock insertion as source latency. rst is active high and asynchronous at the
pin, and is released on chip through a 2-flop synchronizer (LIM-03). One supply, 1.8 V
nominal, timed from 1.60 to 1.95 V. A host on another clock needs a synchronizer
outside this block.

## DEC-19  Checks run on s2b, and checks only stated

| Check | State | Evidence |
|---|---|---|
| Setup and hold, 9 corners | run | sta_est_9corner_s2b_2026-10-30 |
| Cold-slow and hot-fast corners | run | corner_set_s2b_2026-11-20 |
| DRC: route, KLayout, Magic | run | drc_record_s2b_2026-11-20 |
| LVS at transistor level for standard cells | run | lvs_transistor_s2b_2026-11-20 |
| Static IR and EM | run | ir_em_s2b_210_2026-11-28 (headline, 210 sources), ir_em_s2b_2026-10-30 (224 sources), em_signal_clock_s2b_2026-11-22 |
| Equivalence, RTL to routed netlist | run, 6,092 of 6,092 points | equiv_casesplit2_1454_1462_s2b_2026-11-24 |
| Synthesis of the HEAD RTL, tree 068e4c166492f331 | run, netlist a0bf2e0802fbd65d, equal to the record | rtl_head_synthesis_2026-12 |
| SDF gate-level simulation | run, images 0 to 499 at max_ss and at min_ff, and a 40-run sample with SRAM and reset checks | gls_sdf_500_max_ss_s2b_2026-12, gls_sdf_500_s2b_2026-12-04, gls_sdf_img180_interp_s2b_2026-12-21, gls_sdf_sram_sample_s2b_2026-12-05 |
| Dynamic IR | hand estimate only | decap_droop_s2b_2026-11-19 |
| Crosstalk timing | coupling bracket only | si_coupling_s2b_2026-11-19 |
| Metal density and fill | maximum run, 0 items; minimum not run, no fill | density_s2b_2026-11-19 |
| SRAM timing at SS and FF | estimate libraries | LIM-01 |
| DFT, scan, ATPG, MBIST | not in this version | DEC-14 |
| Chip-level precheck | no tape-out | DEC-15 |
| Rebuild on a second machine | one machine only | D-073 |

## DEC-20  Clock period 15.5 ns

On the layout of record, max_ss reaches 0 setup at 14.7466 ns on a register-to-register
path. The other 8 corners are limited by input paths, at 11.04 to 14.61 ns. The
half-cycle SRAM read does not set the limit at any corner (period_sweep_s2b_2026-11-19).

Flow runs before any ECO gave max_ss setup of +0.4476 ns at 15.25 ns, +0.9491 ns at
15.5 ns and +0.9050 ns at 15.75 ns, one run each. Seven runs at or
near 15.5 ns, the record run included, gave +0.5531 to +0.9221 ns before the ECO, adjusted to
15.5 ns. That is a spread of 0.369 ns, with the period varied by up to 0.02 ns and placement density from 39 to 41 %
(flow_spread_s2b_2026-12-21). 15.5 ns leaves +0.7534 ns after the
post-route ECO.

Rejected: 15.25 ns. It met setup and hold, but on one run, with no ECO and no signoff. Its
+0.4476 ns is 0.079 ns more than the spread above. 15.5 ns is not shown to be the fastest
period: with no ECO or signoff, flow runs at 15.0 and 14.5 ns gave +0.4973 and +0.2222 ns of setup
at max_ss and +0.0850 and +0.0695 ns of hold at max_ff (flow_spread_s2b_2026-12-21/spread.tsv:7-8).

## DEC-21  The 9 corners, and cold-slow not claimed

Signoff uses the flow's 9 corners: min, nom and max RC at ss_100C_1v60, tt_025C_1v80
and ff_n40C_1v95. Two more corners were checked on s2b (corner_set_s2b_2026-11-20).
Hot-fast ff_100C_1v95 passes, setup +4.4011 ns and hold +0.0862 ns. Cold-slow
ss_n40C_1v60 fails setup by 1.0869 ns at 15.5 ns, TNS -11.3688 ns, from six launch
registers in the requantizer that all end at one flop. Its setup reaches 0 at
16.5869 ns. With the host latency measured on the cold tree its worst hold is +0.8136 ns,
register to register (cold_host_model_s2b_2026-11-20); with the host latency of the SDC it
is -0.2849 ns on an input path, at 15.5 and at 16.6 ns.

Decision: 15.5 ns over the 9 corners. Operation at -40 C and 1.60 V is not claimed:
setup closes at 16.6 ns, and hold is -0.2849 ns with the host latency of the SDC.

Rejected: a hand buffer ECO. Tried in memory, it closes three of the six registers
and leaves the rest negative (cold_setup_eco_trials_s2b_2026-11-20). A resizer repair
at the cold corner and a two-cycle requantizer both change the layout or the RTL, so
they wait for the next version.

## DEC-22  Die 2084.08 x 2058.56 um, SRAMs in a ring

The die work started on the 3 x 4 macro grid with 40 um channels, and every narrower
die was worse than the one before (D-072, at 19 ns). At 1,900 um setup was +1.1005 ns
but hold failed by 0.0276 ns at max_ss on 2 AXI input paths, with 40 max-cap pins on
SRAM dout1. At 1,750 um hold failed by 0.053 ns with 39 max-cap pins. At 1,650 um it
did not place: macros and halos took 84.7 % of the core. Die width and channel width
moved together on those runs, so they are not a clean width curve.

The ring puts the 11 SRAMs on the die edges, the logic in the middle and all pins on
the north edge. With 40 um channels it passed setup +0.9236 ns and hold +0.1133 ns,
clearing the input hold that failed on the grid, but kept 44 max-cap pins on dout1:
with a 20 um halo a 40 um channel has no standard-cell rows. A 10 um halo gave max-cap
0 at all 9 corners, at the cost of 52 antenna nets against 45, which the post-route
antenna ECO took to 0 (ring_floorplan_2026-10-25). In that ring trial standard cells use 16.3 % of
the core outside the macros; in s2b it is 16.4 % (FLOORPLAN.md).

The earlier die trials at 30 ns in analysis/qor/qor.csv point the same way: at 2,100 um the
ring and the grid both met timing, with 22 and 28 antenna nets. The die of record is
smaller than every one of those 30 ns trials, and the three narrower grid dies at 19 ns above (analysis/ledgers/ledger.csv:123-125) all failed; D-025 ruled out
1,700 um by arithmetic only (die_size_record_2026-11-20). With eleven 455.3 x 446.46 um
macros, the die size follows from the macros (FLOORPLAN.md).

Rejected: the 3 x 4 grid on a narrower die, which failed hold on AXI inputs at 1,900 um
and did not place at 1,650 um; and the ring with 60 um channels, which cleared max-cap
but cost 0.867 ns of data delay on the same or4 cone.

## DEC-23  Five MAC units: four conv lanes and one FC MAC

conv_engine holds a 4-lane mac_array, and fc_layer one mac_unit; each is a 4-stage
pipelined INT8 x INT8 + INT32 MAC. One image is 201,184 MACs in 347,627 clocks, 0.579
MAC per clock, 11.6 % of the 5 units. The two convolutions take 90.1 % of the clocks,
CONV2 alone 62.5 %. FC1 does 0.525 MAC per clock and spends 11,121 clocks waiting for weight
bytes. The weight loader delivers half a byte per clock at best, so more FC MACs would wait
on the loader (mac_efficiency_s2b_2026-11-20).

Rejected: more conv lanes. The 4 MAC units already take 35,869 um2, about 8,970 each
(area_hier_s2b_2026-12-20), and more of them would load the shared requantizer (DEC-08). The
conv layers issue a MAC on only 47,016 of their 313,308 clocks, 15.0 %, and more lanes would
shorten only that part. The dataflow change that would keep them busy belongs to the next
version.

## DEC-24  When I adopted an ECO (written 2026-12-25)

I had no written rule. I adopted an ECO when DRC, LVS and antenna were 0, setup and
hold met at the 9 corners, and equivalence passed.

## DEC-25  The present layout stays, and how its limits were ranked

The layout of record is signed off for what it claims. At the 9 PDK corners and 15.5 ns, setup is +0.7534 ns (max_ss), hold is +0.0643 ns (max_ff) and TNS is 0. Route DRC, Magic DRC and the KLayout flow deck give 0 with the SRAMs excluded or read as abstracts, LVS matches with the SRAMs compared by pins, and antenna is 0. The full KLayout deck gives 79,522 items, all inside the OpenRAM cells (W-DRC-SRAM). With SDF at max_ss, 500 of 500 images give the INT8 digit.

The results outside that set are ranked by whether they would stop a chip from working, and not by size. Hold comes first, because a longer period does not change it: with all coupling doubled it goes from +0.1748 to -0.1283 ns at max_ss. Cold hold, at -40 C and 1.60 V, is -0.2849 ns with the host latency of the SDC and +0.8136 ns with the latency measured on the cold tree, so a parent chip must supply a clock that tracks the block's. Cold setup is -1.0869 ns and closes at 16.6 ns. At 1.40 V, below the signoff set, setup is -5.2999 ns and operation is not claimed.

The order changed after the coupling runs with a measured host clock: hold is then +0.8080 ns and setup is still -0.7838 ns, so setup comes first (coupling_host_model_s2b_2026-12-29, REDESIGN.md item 1).

15.5 ns stays. 16.6 ns is a 7.1 % longer period, 64.5 to 60.2 MHz, in every condition to cover one corner outside the signoff set. The layout stays frozen as well (DEC-14), because a change to it reopens STA, DRC, LVS and gate-level simulation. The limits are stated, and their fixes go to the next revision (docs/REDESIGN.md).

## LIM-01  The flow times the SRAM with TT data at every corner

`sky130_sram_macros` ships exactly one Liberty file for the macro,
`sky130_sram_1kbyte_1rw1r_8x1024_8_TT_1p8V_25C.lib`. The MACROS entry in
pnr/openlane/config.json keys it `*`, so all 9 corners time the 11 macros with TT
arcs: clk1 to dout1 0.363 to 0.508 ns, addr0 setup 0.103 ns, addr0 hold -0.056 ns,
each flat across input slew (lib lines 190-217 and 395-419). The PDK has
no SS or FF Liberty for it. The standard cells around the macros use their own ss,
tt and ff libraries, and the resizer repairs at max_ss, max_tt, nom_tt and min_ff
(LIM-23).

The flow gives no SRAM timing at ss or ff. The table shows how far the SRAM would
have to move from TT before a path fails, measured on so_ef854d9_eco2 with the
flow's SPEF and SDC:

| Check (corner) | Slack with TT SRAM | Fails only if |
|---|---|---|
| Setup from SRAM (max_ss) | +6.473 ns at 30 ns; +5.748 ns at the 28.55 ns limit (DEC-01) | SRAM clk-to-dout delay reaches 16.48x TT at 30 ns (swept); 14.75x at 28.55 ns (linear from the sweep: slack falls 0.41962 ns per unit of derate at every probe) |
| Setup into SRAM (max_ss) | +16.302 ns | the SRAM setup requirement grows by 16.302 ns (from 0.103 ns) |
| Hold from SRAM (min_ff, max_ff) | +15.013 / +15.010 ns | never: slack stays +14.650 / +14.644 ns at zero SRAM delay |
| Hold into SRAM (min_ff) | +0.186 ns (max_ff +0.191 ns) | the SRAM hold requirement grows by 0.186 ns, from -0.056 to +0.130 ns |

Estimate check (2026-10-06): With SS and FF estimate copies of the TT SRAM Liberty (delays x1.93 and x0.62 from sky130_fd_sc_hd ratios; not characterized) setup from the SRAM is +6.060 ns at max_ss_100C_1v60 (fails only at 16.47 x the TT delay) and the worst hold into the SRAM +0.165 ns at min_ff_n40C_1v95; signoff slacks still use TT (D-059; docs/evidence/sram_corner_est_sta_2026-10-06).

Half-cycle read (2026-10-06, D-065): on the adopted floorplan the SRAM read keeps +0.955 ns at a 19 ns period with the SS estimate (floor 17.09 ns) and +1.368 ns with TT data (floor 16.264 ns) at max_ss_100C_1v60; no deliberate SRAM clock skew is needed at 19 ns (docs/evidence/sram_halfcycle_read_2026-10-06). New RTL (2026-10-07, checked at 30 ns): the half-cycle read keeps +9.164 ns at max_ss_100C_1v60 with TT data, period floor 11.672 ns; it is now a register right after the SRAM (act_rd_data_w), so the 17.1 ns revisit trigger of D-065 no longer applies (docs/evidence/macro_halfcycle_2p6_2026-10-07).

For scale, the PDK's own standard-cell libraries, interpolated at one common table
point per arc, give delay ss/tt of 1.32 to 1.93 over 8 arcs, and move the
`dfxtp_1` hold requirement by +0.023 ns from tt to ff. The setup factor is 8.5x
the worst standard-cell ss/tt ratio; the hold shift is 8.0x the flop's tt-to-ff
shift. The flop is a scale reference, not a bound: the macro's sense amplifiers and
latches are not a flop.

Not modelled: the SRAM output slew at ss (TT 0.002 to 0.016 ns) driving the next
cells, and pin capacitance changes. Method: `set_timing_derate -cell_delay` on the
11 SRAM instances only; it replaces the SDC's 5 percent derate on them, so k = 1.05
late and 0.95 early reproduce the flow slacks. Evidence: `docs/evidence/sram_sensitivity_eco2_2026-09-30`.

Closure path: SS and FF Liberty for the macro, characterized from
`sky130_sram_1kbyte_1rw1r_8x1024_8.spice` and calibrated against the TT file, then
9-corner STA with those libraries. Until then this entry stays open.

Fast-corner hold (2026-09-28). The fast corner can be evaluated: the flow maps the SRAM's single TT Liberty to every corner, and the std-cell ff_n40C_1v95 Liberty is loaded. On so_9cb842f_eco2 with min SPEF: worst hold +0.312 ns (reg to reg), THS 0. What remains unmeasurable is the SRAM's own arcs at ss and ff; they are typical at every corner until the SRAM is characterized at those corners.

## LIM-02  The router does not check some enclosure rules

Every detailed-routing run reports:
```
[DRT-0349] LEF58_ENCLOSURE with no CUTCLASS is not supported.
Skipping for layer mcon / via / via2 / via3 / via4
```

This is not a PDK version mismatch. Standard cells, IO and macros all resolve to
volare `0fe599b2`. The sky130 tech LEF carries LEF58 enclosure rules that this
OpenROAD build's parser does not implement.

Magic and KLayout DRC catch enclosure violations on those five layers. The router does not
check them while it routes.

## LIM-03  Reset release is timed at 9 corners

On the layout of record the release from the synchronizer is timed at 9 corners
(docs/WAIVERS.md, LIM-03). Worst setup is +2.4644 ns at max_ss and worst hold +0.2651 ns at min_ff
(lim03_reset_deassert_s2b_2026-11-21/README.md:7-8). The paragraphs below describe an earlier
netlist; rst_conv and rst_axi are not in the RTL of record.

An earlier entry claimed `set_false_path -from [get_ports rst]` left the
synchronous deassert path untimed. That was wrong, and the netlist says so:
`rst_synced`, `rst_conv` and `rst_axi` appear on 887 of the 1000 reported setup
paths, worst path through `rst_conv` has `+23.325 ns` slack, and `rst_synced` is
never a start point. The false path correctly kills only the asynchronous arc
from the `rst` port through the synchronizer.

Recovery and removal apply to asynchronous set and reset pins, and only the 2
synchronizer flops have one: SET_B, a false path in signoff (W-RSTSYNC has the measured values).
`sky130_fd_sc_hd` has no synchronous-reset flop. Synthesis mapped 2,510
`dfxtp_2` and 2 `dfstp_2`; `dfxtp_2` has no reset pin, so every synchronous
reset became a mux on the data path. `rst_conv` appears at 123 sites as `.A` /
`.B` / `.B1` into and2, nor2 and a21o cells. (Cell counts are for the netlist of
that time.)

What is left unconstrained is the shape of the reset tree. The hand-placed
buffers are gone (REF-01, REF-03); the resizer builds the tree under
`set_max_fanout 16`, and the deassert edge is timed as data at every flop.

## LIM-04  Global routing was configured optimistically

`GRT_ADJUSTMENT` at 0.05 tells the global router to assume almost no capacity
derating. The result is a clean GRT handing unroutable guides to detailed
routing. 0.3 was tested (`grt_probe_03`, `sram_v11_grt03_nodiode`) and not
adopted at the time. That was the wrong call and it is being reversed.

Correction 2026-09-24. GRT_ADJUSTMENT never reached the metal layers. OpenLane's
set_layer_adjustments.tcl applies it to every layer, then overwrites each routing
layer, in order from li1, with the matching entry of GRT_LAYER_ADJUSTMENTS, with no
skip for zeros. The PDK list is 0.99, 0, 0, 0, 0, 0, so li1 got 0.99 and met1 to met5
got 0 in every run so far, including the 0.3 probe and fpsweep_1. Global routing
assumed full track capacity on all five metals. The setting that matters is
GRT_LAYER_ADJUSTMENTS. Evidence: docs/evidence/grt_layer_adjustments_2026-09-24.txt.

## LIM-05  RTL-to-netlist equivalence: partial by EQY, proved by a register cut (D-057)

EQY splits the design into 129 partitions. With sat at depth 10, 75 are proved,
53 are unknown, 1 stopped at the memory limit, and none is not equivalent. The
cause is naming: the synthesized netlist writes every register bit as its own
one-bit wire while the RTL keeps buses, so only 78 names pair up, most partitions
are large, and sby with z3 needs more than the 5.9 GB this machine has (5,177 MB
on the smallest FSM partition before it was stopped). Splitting the gold buses
with Yosys splitnets raised the matched names to 2,164, but partitioning then
failed on a conflict (gold fb_wr_addr[0] matched both fb_wr_addr[0] and
_27847_.mux_2to10_out_X), and a gate-nomatch rule on cell-internal names did not
clear it.

What would remove it: more memory for sby, or a netlist writer that keeps buses.
Until then the unproven logic is exercised only by simulation; gate-level
simulation of the same netlist on 10 images agrees with RTL.
Evidence: docs/evidence/eqy_2d81b63/summary.txt.

Correction (2026-10-05). the partial EQY result above ran on netlist cb9a875a, not on the signed-off
synthesis netlist 027c3a48. Equivalence of 027c3a48 to the RTL is now proved by a register cut for every
input from every state reachable after reset, under stated assumptions (D-057,
docs/evidence/rtl_netlist_equiv_2026-10-05). The partial result above is kept as history.

## LIM-06  Floorplan results measured on the nine-macro, ROM-in-logic design (closed 2026-09-26)

The floorplan sweep runs while the weights are still a synthesized ROM. If DEC-02
later moves them into SRAM, about 9,510 cells leave the logic (standalone estimate)
and two more 455.3 x 446.46 um macros enter, raising macro coverage of the die from
37.8% to 46.2%. Density, congestion and the winning arrangement would not carry over.
Budget reserved for that case: three runs, repeating the control, the winning
arrangement and one density setting. Expected to carry over unchanged: the
GRT_LAYER_ADJUSTMENTS setting, the antenna strategy, the tap distance and the PDN fix.

Closed 2026-09-26: the winning floorplan and the routed run drt_a068e00 use the
eleven-macro design with the weights in two SRAM banks (weight_buffer.v, no weight_rom.v in
VERILOG_FILES), so these floorplan results no longer rest on the ROM-in-logic netlist.

## LIM-07  The netlist is pinned by an unused wire

rtl/top/mnist_cnn_top.v keeps `wire pool_done_sig;`, which is undriven and unused.
Deleting it moves synthesis from netlist cb9a875a (30,056 cells, 320,835.21 um2) to
3667bf22 (30,382 cells, 324,656.37 um2): 326 more cells and 1.19% more area from an
edit with no logical effect. The wire stays so the EQY result, the 10-image
gate-level simulation and the fp_base_707e3eb baseline, all measured on cb9a875a,
stay valid through the floorplan sweep (docs/evidence/eqy_2d81b63/summary.txt,
docs/evidence/gls_2d81b63/gls_10img_results.txt, analysis/ledgers/ledger.csv).

What it shows: one edit with no logical effect moved area by 1.19%, so an area delta
of that size between two RTL versions is not evidence that the RTL got better. The
pin ends at the next RTL change, which re-synthesizes and re-runs EQY and GLS.
Evidence: docs/evidence/netlist_pin_pool_done_sig_2026-09-25.txt.

Closed 2026-09-26: the RTL now synthesizes to netlist 027c3a48d312 (22,929 cells, run
p3_die2200_rsz_8e8feb4), so the pin has ended. EQY and gate-level simulation must be rerun on
the new netlist in post-route verification.

Removed 2026-10-01 on the address-rewrite branch. On this RTL (shared requantizer, 9e93084)
the synthesized netlist is byte-identical with and without the wire (sha256 a2866b8e), and so
is worst setup slack at a 20 ns clock, -2.446 ns (docs/evidence/phase2_noise_20ns_2026-10-01,
runs p2n_before_20ns and p2n_after_20ns). The 326-cell figure above stays as the measurement
on the cb9a875a-era RTL.

## LIM-08  Antenna violations are fixed by repair, not by heuristic diodes

RUN_HEURISTIC_DIODE_INSERTION is off and antenna repair is on. The earlier flow's heuristic
insertion placed 55,095 diodes and still left 1,761 violating nets (earlier floorplan
runs). After detailed routing of drt_a068e00, the antenna checker reports 26 violating nets and
27 pins (docs/evidence/detailed_route_drt_a068e00/summary.txt). Signoff needs 0; the signoff
run's antenna count is the number that counts.

## LIM-09  RTL-to-netlist equivalence is not checked inside the flow

RUN_EQY is off. The flow's EQY step would repeat the check LIM-05 already describes as partial on
this netlist style: register bits written as separate wires, and a memory limit near 5.9 GB. EQY
runs as its own step in post-route verification, on the synthesis and final netlists, and the
result is reported there.

## LIM-10  Linter warnings do not stop the flow

ERROR_ON_LINTER_WARNINGS is off. In run drt_a068e00 the linter reports 442 TIMESCALEMOD warnings
and 0 others, all on files outside rtl/: the blackbox stubs OpenLane generates for the SRAM macro.
OpenLane's own waiver file does not cover that code, so turning the switch on would stop every run
on files this design does not own.

## LIM-11  Magic's reader messages on the vendor SRAM GDS are checked by an allowlist, not treated as fatal

MAGIC_CAPTURE_ERRORS is off. Every Magic step that reads the full chip GDS (LEF writing, DRC, SPICE extraction) prints messages about the vendor SRAM layout that OpenLane would otherwise treat as fatal. Read in full (get_bbox.log of so_013c252, 310 lines), the SRAM GDS gives exactly two kinds. In 292 lines, contact cells contact_7, contact_14 and contact_19 are placed twice at the same position inside 9 SRAM cells, as identical copies that change no geometry. In 18 lines, shapes in 4 bitcells sit on 5 layers that Magic's tech file does not map; the PDK's KLayout layer file (sky130A.lyp) names them cfom.maskAdd 22/21, cfom.maskDrop 22/22, cp1m.maskAdd 33/43, cp1m.maskDrop 33/42 and boundary 235/0. These are mask-adjustment and boundary layers, not the drawing layers Magic's DRC and extraction use; stream-out copies them byte for byte from the vendor GDS, and KLayout reads them.

scripts/checks/magic_log_check.py holds those exact pairs and fails a run on any other Magic error line. Magic stops printing after 100 errors in some steps, so messages past that point are not seen there; the DRC counts, LVS and XOR stay the gates. Evidence: docs/evidence/magic_streamout_fix_2026-09-26/.

## LIM-12  Magic DRC checks the SRAM macros as abstracts; KLayout DRC reads their full layout

MAGIC_DRC_USE_GDS is false, so Magic builds the layout from the routed DEF with each SRAM as its abstract view. On the full GDS, Magic flattened the 11 SRAMs, reached 5.2 GB with 7.1 GB of swap on this 5.9 GB machine, and was stopped (so_7176486b, step 64). On s2b the KLayout flow deck gives 21 items with the SRAMs included and sky130A.lydrc gives 79,522, all in SRAM cells (WAIVERS W-DRC-SRAM).

Superseded by LIM-13: the setting is macro again. MAGIC_MACRO_STD_CELL_SOURCE changes from macro to PDK. In macro mode Magic placed the two FN weight banks 455.3 um right of their DEF position, past the die edge, while KLayout matched the DEF, which gave 9,294,475 XOR differences; in PDK mode Magic places them at the DEF position. Evidence: docs/evidence/magic_macro_mode_2026-09-27/summary.txt.

## LIM-13  Weight banks placed N; Magic stream-out back to macro mode (supersedes the PDK part of LIM-12)

Run so_6345dd7 used PDK mode. Its KLayout XOR found 16,146,282 differences, all inside the 11 SRAM macros (cp1m and cfom mask layers, licon1, labels, pins, boundary, via): PDK mode redraws the SRAM interiors from Magic's own reading instead of copying the vendor GDS. Macro mode copies the vendor bytes but offsets any flipped instance by one macro dimension per flipped axis: FN moved +455.30 um in x (docs/evidence/magic_macro_mode_2026-09-27), S moved +455.30 um in x and +446.46 um in y (docs/evidence/magic_orientation_S_2026-09-27). N instances are exact. The two weight banks are therefore N at unchanged coordinates, with macro mode (commit f04cfae). Cost: their ports face the core edge instead of the logic, so the weight read routes are longer; run 5 STA measures it. Rejected: waiving XOR, and patching instance transforms in the GDS after stream-out. KLAYOUT_XOR_THREADS is 1 after a 10.7 GB XOR peak in run 4. MAGIC_DRC_USE_GDS stays false as in LIM-12.

Closed 2026-09-27: run so_2064a48 with the weight banks at N in macro mode has KLayout XOR 0 and all 11 SRAMs at their DEF positions in the GDS (docs/evidence/orientation_N_run5_2026-09-27).

LIM-13 correction (2026-09-27): 16,146,282 above, and in the message of commit f04cfae, is the XOR count after 47 of 51 layers. The final total in run so_6345dd7 is 16,770,631 (so_6345dd7.flow.out). The conclusion is unchanged.

## LIM-14  The 44 unconstrained endpoints are tie-cell driven; no SDC change

checks.rpt of run so_6345dd7 (max_tt_025C_1v80) lists 44 unconstrained endpoints: 28 s_rdata bits, 2 s_rresp, 2 s_bresp, wmask0 on all 11 SRAMs, and the D pin of one set flop. Every one is driven by a sky130_fd_sc_hd__conb_1 tie cell (33 LO, 11 HI), so no timing path ends there (docs/evidence/unconstrained_endpoints_2026-09-27/drivers.txt). The AXI responses are fixed at OKAY, only the 4 result bits of s_rdata carry data (those 4 are timed through buf_4 drivers), and the SRAMs write whole bytes. The SDC already sets output delays on all outputs. The layout of record has the same 44 at all 9 corners (docs/evidence/log_checks_s2b_2026-11-18, unconstrained_44.txt and unconstrained.txt), listed in WAIVERS LIM-14.

## LIM-15  SRAM input timing arcs are extrapolated (vendor tables stop at 0.04 ns input slew)

How it was found, and the fix that came with it: run so_6345dd7 (run 4) ended with 580/501/408 max-slew violations (max/nom/min corner) against the SDC limit of 0.75 ns, worst 2.027 ns on u_feat_buf.g_sram[0].u_sram/din0[6] (docs/evidence/max_slew_run4_2026-09-27). DESIGN_REPAIR_MAX_WIRE_LENGTH and GRT_DESIGN_REPAIR_MAX_WIRE_LENGTH were 0, which disables wire-length buffering; the worst net has a buf_12 driver and 5 loads, so its slew is set by wire RC across the die, not by drive strength. Both are set to 1000 um from run 6; exit: 0 max-slew violations at all three corners. The limitation: the vendor SRAM Liberty tables are characterized for input slews up to 0.04 ns (index 0.00125, 0.005, 0.04), below what sky130 standard cells can drive onto these pins, so STA extrapolates every SRAM input arc. This stays a stated limitation; its status on so_ef854d9_eco2 (all 220 address pins, input slew up to 0.340 ns at ss, bounded) is in WAIVERS LIM-15 / W-SLEW.

Update 2026-10-06 (D-060): Target 0.077 ns at max_ss (0.04 ns x 1.93) for the SRAM address pins; 216 of 220 above it at max_ss today; 216 of them driven by resizer repair buffers; median wire fraction 0.34 so the fix is driver sizing; STA unaffected (flat tables); behaviour above 0.04 ns unmeasured (docs/evidence/sram_addr_slew_2026-10-06). The final re-signoff exit lists every SRAM addr0/addr1 max_transition row at or below 0.077 ns at max_ss.

Update 2026-10-06 (D-064): on the adopted floorplan a full run with a repair-only SRAM Liberty (address max_transition 0.077 ns) left 220 of 220 address pins above 0.077 ns at max_ss (worst 0.367 ns) against 219 of 220 (worst 0.430 ns) without it. The resizer repairs toward the limit it is given, so the copy was not adopted; the fix moves to the final run on the next RTL revision. Mid-flow figures are nom_tt and the post-route figure is max_ss; at max_ss the corner and wiring shares are not separated (docs/evidence/sram_addr_slew_repair_lib_2026-10-06).

## LIM-16  Antenna repair margin 25% and 5 iterations, with wire-length repair

Run so_2064a48 ends with 59 nets (73 pins, 78 side-area checks: met3 33, met1 31, met2 14) over the antenna limit after detailed routing, worst 10.96x on u_feat_buf.rd_addr[8] into a resizer wire buffer, smallest 1.01x (docs/evidence/antenna_run5_2026-09-27). The repair step, which runs on the global route before detailed routing, reported itself done (28 violations, 42 diodes, then 2 and 2), so the gap is between the global-route estimate and the real route. OpenLane 2.3.10 has no antenna repair after detailed routing. From run 6: GRT_ANTENNA_MARGIN 10 to 25 and GRT_ANTENNA_ITERS 3 to 5, together with the 1000 um wire-length repair (DESIGN_REPAIR_MAX_WIRE_LENGTH and GRT_DESIGN_REPAIR_MAX_WIRE_LENGTH, from run 6) that shortens the worst long nets. Heuristic diodes stay off (restored default). Exit: 0 antenna nets; any residual is fixed after detailed routing with repair_antennas and an incremental re-route.

## LIM-17  Magic DRC signoff method: full standard-cell views with SRAM abstracts

Magic DRC on the DEF with LEF views (OpenLane default when MAGIC_DRC_USE_GDS is false) reported 2,560 nwell.4 errors that are an artifact: the tap cell's LEF view has nwell but no N+ tap layers (docs/evidence: run so_2064a48 64-magic-drc). Magic DRC on the full GDS flags 9.67M+ boxes on 6 rules, all inside the 11 vendor SRAM arrays and none at their edges or in the standard-cell area (docs/evidence/magic_drc_fullgds_partial_2026-09-27), and on this 6 GB machine it swaps past 12 GB. The signoff Magic DRC is therefore the hybrid run: standard cells from full .mag views, SRAMs from LEF. On run so_2064a48 it reports 0 (docs/evidence/magic_drc_hybrid_run5_2026-09-28). The SRAM interiors rest on the vendor's verification; their boundaries with the routing are covered by KLayout DRC on the full GDS (0) and the location split above.

## LIM-18  OpenLane's Magic DRC step is off from run 6; the hybrid Magic DRC is the signoff check

RUN_MAGIC_DRC is false from run 6. OpenLane 2.3.10 offers Magic DRC on the DEF with LEF views (false nwell.4 errors, LIM-17) or on the full GDS (vendor SRAM interiors, memory past this machine). The signoff Magic DRC is the hybrid run of LIM-17 on each routed DEF.

## LIM-19  Pre-route RC calibrated to RCX

Run so_2064a48 had 246 post-route slew violations at the 0.75 ns SDC limit that the pre-route checks never saw. Measured on its routed DEF against the RCX SPEF: tech-LEF wire capacitance (area plus substrate edge, no coupling) is low by a median 2.01 on 1,000 random nets (p10 1.69, p90 2.23, same on every layer); the pre-route estimate averages resistance over met1 to met5 although these nets run 60% on met1/met2 (long-net wire R 1.14 over the per-layer LEF value). OpenLane 2.3.10 has no config variable for layer RC; set_rc.tcl reads LAYERS_RC and VIAS_RC from the environment, and OpenLane passes os.environ to every step (step.py, tclstep.py). pnr/openlane/rc_calibration.env holds LEF capacitance x 2.01 and wire resistance x 1.14 for li1 to met5 plus LEF via resistances, and is loaded before the flow. Exit: post-route slew at 0.75 ns is 0. The 220 SRAM address pins against the vendor 0.04 ns table limit stay under LIM-15.

## LIM-20  Clock source model, clock-tree slew target, PnR fanout margin

Run so_4187da2 left 5 clock slews, 16 data-net and 6 clock-net fanout violations. (1) The SDC drove clk with sky130_fd_sc_hd__inv_2 like any data input; that inverter drives 1,726 um to the clock root at 1.05 ns. clk is now excluded (all_inputs -no_clocks) and given set_input_transition 0.15, the same edge as set_clock_transition. (2) CTS_MAX_SLEW 0.5 ns: SRAM clock pins reached 0.84 and 0.78 ns with no clock-tree slew target. (3) The 16 data nets had exactly 16 real loads plus 1 or 2 antenna diodes inserted after the resizer; syn/constraints_pnr.sdc (PNR_SDC_FILE) differs from the signoff SDC only in set_max_fanout 14, signoff keeps 16. (4) The 6 clock nets branch to 17-21 clock-tree buffers; the installed CTS has no max-fanout option, so clustering settings are tested at the CTS stage before any change.

## LIM-21  Clock-tree sink clustering: max diameter 100 um, size 13

After LIM-20, clock-net fanout was the only fanout violation left (11 branch nets over 14 at CTS, worst 23). Clustering size 16 (the project setting) vs 12 left the cluster count unchanged (384 vs 385), so size was not the binding limit; the 50 um default max diameter was. Diameter 100 cut clusters to 234 and branch violators to 0; diameter 150 brought SRAM clock-pin slew above 0.75 ns. At diameter 100 with size 14, every leaf net carried 14 sinks plus 1 CTS dummy clkbuf load, so size is 13. Result at CTS-stage STA: 0 fanout, 0 clock slew over 0.75 ns, skew 0.769 ns (was 1.021), 285 clock buffers (was 413). Evidence: docs/evidence/cts_clustering_2026-09-28/summary.txt. Post-route fanout with antenna diodes is checked in the next full run.

## LIM-22  Post-route antenna ECO; 3 fanout nets carried to run 8

Run so_9cb842f ended with 47 antenna nets after the flow's global-route-stage repair (margin 25, 5 iterations): detailed routing changes the wires after that repair. OpenLane 2.3.10 has no post-route antenna step, so a post-route ECO was run in OpenROAD on a copy of run 7's detailed-routing input: detailed_route with -save_guide_updates, then repair_antennas -iterations 1 -ratio_margin 25 and detailed_route again, twice. Antenna nets went from 47 to 1 to 0, route DRC 0 after each pass, diodes 423 to 537, reroutes 443 s and 306 s against 1370 s for the full route. Two conditions found by measurement: without -save_guide_updates the second route fails (DRT-0218, stale global-route guides), and repair_antennas leaves each new diode's 4 power pins unconnected, so global_connect must follow every repair (456 floating pins to 0). Signoff chain so_9cb842f_eco2: LVS, XOR, KLayout DRC and route DRC 0, antenna 0, setup/hold +10.198 / +0.575 ns (run 7: +10.194 / +0.575), power +0.003 mW, disconnected pins 88 as in run 7. Remaining: 3 nets at fanout 17-18, each 14 logic loads (the PnR limit) plus 3-4 antenna diodes added after the resizer; a post-route buffer split was tried and stopped at DRT-0218 because this OpenROAD build cannot reroute after a manual netlist change. Decision: record here; root fix in run 8 is set_max_fanout 12 in the PnR SDC so diodes fit under the signoff limit of 16. Evidence: docs/evidence/antenna_eco_run7_2026-09-28/.

## LIM-23  All 9 PDK corners analysed and repaired from run 8

Until run 7 the flow analysed and repaired only tt (STA_CORNERS min/nom/max tt, RSZ_CORNERS max/nom tt, violation gates *tt*), on the premise that the fast corner could not be evaluated without an SRAM ff Liberty. Standalone STA on so_9cb842f_eco2 showed the premise wrong and found 949 max-slew violations at ss_100C_1v60 against the SDC's 0.75 ns limit that no step had repaired. From run 8: STA_CORNERS are the PDK's 9 (min/nom/max x tt_025C_1v80, ss_100C_1v60, ff_n40C_1v95), RSZ_CORNERS max_ss, max_tt, nom_tt, min_ff, and the setup and hold gates cover all corners. PnR set_max_fanout goes from 14 to 12 (LIM-22). Exit for run 8: 0 setup/hold violations and 0 max-slew violations at 0.75 ns at every corner, apart from the SRAM address pins' vendor 0.04 ns limit (LIM-15).

## LIM-24  Resizer slew margins from 5/10 to 20/20

Run so_3660582 (all 9 corners, LIM-23) met setup and hold at every corner, cleared fanout and cap, and cut ss max-slew violations at 0.75 ns from 949 to 10 (max_ss), 2 (nom_ss) and 2 (min_ss), on 3-4 nets: the two SRAM csb1 nets (single-load, driven by or3b_4 and or4_4 across the die; worst 0.869 ns), one a21oi_4 net and one long-wire repeater. Cause: the resizer repairs slew against estimated parasitics with a margin of DESIGN_REPAIR_MAX_SLEW_PCT (project value 5, from bulk config snapshot 86767a7 with no recorded reason; OpenLane default 20) and GRT_DESIGN_REPAIR_MAX_SLEW_PCT (default 10); the extracted post-route slew exceeds the estimate by up to 16%. From run 9 both margins are 20. Exit: 0 max-slew violations at 0.75 ns at every corner, apart from the SRAM address pins' vendor 0.04 ns limit (LIM-15). Evidence: docs/evidence/signoff_run8_2026-09-29/.

## LIM-25  The training epoch was picked on the test set

The RTL gives the digit of the bit-exact INT8 model on 10,000 of 10,000 test images (rtl_regression_sharded_2026-11-20 and rtl_regression_10k_s2b_2026-11-24), and this limit does not change that. The accuracy is 99.03 % on the MNIST test set (accuracy_fp32_10k_2026-10-28).

model/train.py measures the accuracy on the test set after each of the 20 epochs and saves the best one, because the training has no validation split. On 50,000 QMNIST test images that neither training nor the epoch choice used, these weights give 98.70 %, 49,351 right, 95 % interval 98.60 to 98.80 % (accuracy_qmnist_2026-12-28); the cause of the difference is not separated. The quantization scales come from 1,000 training images and are not affected.

New weights cost a new netlist and layout, because the 66 biases are in logic. Rev 2 holds out 5,000 training images for the choice of the epoch and measures the test set once.

## Known tool issues (pinned or worked around)

- Magic version. OpenLane 2.3.10 requires Magic below 8.3.606. From 8.3.606 Magic parses the FIXED_BBOX property in lambda, so the flow's scripts (read.tcl line 79, mag_gds.tcl lines 47 and 54) double the macro bounding box and the die boundary: flipped macros land in the wrong place in the Magic GDS and the prBoundary is twice the die (D-050, D-062). Fixed upstream in LibreLane 3.0.0 (PR #887, commit b44bfb4). This repo pins Magic 8.3.489, the version OpenLane 2.3.10 itself pins, and scripts/run_flow.sh refuses any other version (f367f58).
- ioplace_parser 0.4.0. The published 0.4.0 wheel declares antlr4-python3-runtime >=4.9.0,<4.10.0 but ships a parser generated by ANTLR 4.10.1; under the declared runtime the import fails (TypeError: ord() expected string of length 1, but int found), which stops the custom IO placement step of OpenLane 2.3.10. Workaround here: antlr4-python3-runtime 4.13.2 placed first on PYTHONPATH for flow runs only. Not reported upstream as of 2026-10-06; draft report in docs/upstream/ioplace_parser_0.4.0_antlr.md.
