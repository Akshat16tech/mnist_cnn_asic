# SDC history

> History file: numbers belong to the run or date they name and are not current. The current SDC is described in docs/CONSTRAINTS.md, and current results are in docs/RESULTS.md.

Full text of the two SDC files as they stood at commit e6271674f5 (period set to 19 ns, the signed-off
run p63_19ns_eco), moved here on 2026-10-08 when their comments were shortened. The live lines did not
change: both files, with comments and blank lines removed, are identical before and after.
Some comments in the copies below were edited later for punctuation and wording, so the copies no
longer give the hashes. The unedited files are constraints.sdc and constraints_pnr.sdc in
docs/evidence/period_sweep_2026-10-08/sweep/sdc19/.

## syn/constraints.sdc

sha256 before: 6fec7bbdd60b84742bf33052224792016d88040106a0dc54cd4fae2d4ddaa370
sha256 after:  adefde95123094b1f245bc281e4f969ca3176b21088c80f11ba2282cba74f61c

```tcl
# constraints.sdc - sky130 timing constraints - THE canonical SDC
#
# Roadmap-v3 item 0E, resolved 2026-08-12. There were two SDC files: config.json
# pointed at this one (v1 content) while the audited, corrected file was
# constraints_v2.sdc, which NO run ever used. Two constraint files with
# different clock periods, one of them dead, is a provenance defect in itself.
# v2's content is adopted here and constraints_v2.sdc is retired. There is now
# exactly one SDC. (v2 is recoverable from git history if ever needed.)
#
# CHANGELOG vs v1 (audited 2026-08-10 against baseline_v3 STA warnings; adopted
# 2026-08-12 after confirming the removed exceptions were inert - see below):
#   - REMOVED  set_false_path -through u_rst_sync/sync_ff[0]
#              Hierarchical name destroyed by SYNTH_HIERARCHY_MODE=flatten.
#              The port-based reset exception below survives flattening and is
#              what actually covers the reset tree; it was already present in v1
#              alongside this one, so nothing is lost.
#   - REMOVED  2x set_multicycle_path s1_weight -> s3_acc
#              No such path exists. rtl/mac/mac_unit.v has TWO register stages:
#              s1_weight (:32) -> s2_product <= s1_weight*s1_act (:34) ->
#              s3_acc <= s3_acc + s2_product (:38). No path both starts at
#              s1_weight and ends at s3_acc, so the exception matched nothing.
#              The MAC is fully pipelined at 1 result/cycle and needs no MCP.
#   - ADDED    set_driving_cell on all inputs (v1 assumed ideal drivers). This
#              is the ONLY substantive timing change in this file - it makes
#              input paths harder, not easier.
#   - REMOVED  rst from set_input_delay: rst is asynchronous and already carries
#              set_false_path -from [get_ports rst]; an input delay on it
#              constrains a path that is not timed.
#   Net effect: 132 STA warnings -> 0. Timing becomes MORE constrained, not less.
#
# THE REMOVED EXCEPTIONS WERE PROVEN INERT, not merely believed to be.
# canonical_v2 ran with v1 (all three exceptions present) and its own
# warning.log reports them matching zero objects:
#     [STA-0361] net 'u_rst_sync/sync_ff[0]' not found.      x78
#     [STA-0471] no valid objects specified for -from.       x156
#     [STA-0473] no valid objects specified for -to.         x156
#     [STA-0472] no valid objects specified for -through     x78
# So canonical_v2's +4.909 ns worst setup slack was measured with these
# exceptions present but contributing nothing. Removing them cannot move
# timing. See docs/DEBUG_JOURNAL.md D-008.
#
# CLOCK PERIOD - 30 ns. CLOCK_PERIOD in pnr/openlane/config.json and
# create_clock here are independent and MUST be edited in lockstep. They agree
# at 30 ns. Chosen on evidence: canonical_v2 closed at 30 ns with worst setup
# slack +4.909 ns and worst hold slack +0.093 ns at max_ss_100C_1v60
# (55-openroad-stapostpnr/max_ss_100C_1v60/{max,min}.rpt, 1000 paths each).
# 32 ns was NOT adopted because it is unproven: sweep_32ns never finished - no
# final/metrics.json, and its log stops mid detailed-route at "70% with 9060
# violations".
#   Caveat worth carrying: baseline_v3b, also at 30 ns and also on v1, reports
#   setup WNS -0.535 / hold WNS -0.160 at max_ss. It differs from canonical_v2
#   by using honest macro views (a2b9443). 30 ns is therefore demonstrated to
#   close on canonical_v2's macro views and demonstrated NOT to close on
#   baseline_v3b's. Do not quote a closure claim without naming the run.
#
#   SUPERSEDED 2026-08-26: both runs cited above belong to the RETIRED canonical
#   line (docs/RETIRED_CANONICAL.md). Their macros are hand-generated abstracts
#   understating real sky130 SRAM area by 7.25x. The 30 ns period is carried
#   forward into the sram line unchanged, but NO closure claim from either run
#   transfers. The sram line signs off at three tt corners only, because
#   sky130_sram_macros ships one Liberty (TT_1p8V_25C).
#
# mnist_cnn_top.v hand-instantiates sky130 buf_4/buf_16 for the reset tree
# and conv_bank_sel, and DESIGN_REPAIR_REMOVE_BUFFERS is false in config.json to
# protect them. Those INSTANCES are deliberate; the SDC exceptions removed above
# were not protecting them (see the warning counts). The port-based reset
# exception below is what covers that tree.

# ---------------------------------------------------------------------------
# CLOCK PERIOD DERIVATION -- added 2026-09-06.
#
# The 30 ns period was inherited, not derived. Its only justification on record
# was canonical_v2's +4.909 ns worst slack at max_ss_100C_1v60 -- a run whose
# three macros had EXTRA_LIBS: None, so ~23 KB of memory contributed no timing
# arcs at all. That number cannot support a period.
#
# Derived here from the current design's own worst path.
# Source: RUN_2026-08-29_00-51-54/44-openroad-stamidpnr-3/max.rpt, nom_tt.
#
# BINDING PATH -- 144 of 1000 reported paths are SRAM-launched half-cycle, and
# all 7 worst paths (slack 7.258 to 7.306 ns) start at
# u_feat_buf.g_sram[3].u_sram. The 8th path jumps to 8.327 ns. The OpenRAM read
# port launches on the FALLING edge -- confirmed in the Liberty and in
# rtl/sram_models/, where the array is accessed on negedge -- so every feature
# buffer read gets HALF the clock period, not the full period.
#
#   launch    15.000  falling edge
#           +  1.607  clock insertion to g_sram[3]/clk1       -> 16.607
#           +  0.577  SRAM clk1 -> dout1[1]                   -> 17.183
#           +  1.693  11 repair buffers on u_feat_buf.dout1_bus[25]
#           +  0.723  mux4_2 _37509_ (the 8:1 bank output mux)
#           +  4.561  ~22 logic stages to _57194_/D           -> 24.161
#   capture   30.000  rising edge
#           +  2.028  clock insertion                         -> 32.028
#           -  0.500  clock uncertainty                       -> 31.528
#           -  0.110  library setup                           -> 31.418
#   slack = +7.258 ns
#
#   data path, SRAM output to endpoint D:  7.554 ns
#   usable half-cycle window:              15.000 - 1.607 + 2.028 = 15.421 ns
#   occupancy:                             49.0 %
#
# MINIMUM SUPPORTED PERIOD at nom_tt:
#   T/2 - 1.607 + 2.028 - 0.500 - 0.110 >= 7.554
#   T >= 15.49 ns
#
# The design runs at 30 ns, 1.94x that. The margin is NOT spare capacity:
#   - Only nom_tt / min_tt / max_tt can be evaluated. sky130_sram_macros ships
#     one Liberty file, TT_1p8V_25C, so ss and ff do not exist for the macros.
#   - On the retired canonical line, which had 9 corners, the tt-to-ss setup
#     spread consumed 14.8 ns of the 30 ns budget (baseline_v3b: +14.30 at
#     max_tt, -0.53 at max_ss). Applying that spread to 15.49 ns gives a
#     negative result.
#   - 30 ns is therefore retained, and is defensible as headroom against an
#     UNMEASURABLE corner rather than as a characterised operating point.
#
# What would make it a characterised point: an ss Liberty for the SRAM, or a
# frequency sweep. Neither exists. 27 of 28 runs are at 30 ns; sweep_32ns is
# the only other point and it never finished.
# ---------------------------------------------------------------------------
create_clock -name clk -period 19 [get_ports clk]

set_clock_uncertainty -setup 0.5  [get_clocks clk]
set_clock_uncertainty -hold  0.25 [get_clocks clk]
set_clock_transition  0.15        [get_clocks clk]

# I/O delays: split -min/-max (D-012). A single 2.0 served BOTH checks, which
# silently over-constrained setup and under-constrained hold. The -min value is
# the hold-critical one: it asserts the earliest the master's output can change
# after the clock edge, and hold slack moves 1:1 with it.
#
#   -max 6.0  = 20% of the 30 ns period. A conventional budget for a cross-block
#               or off-chip master. The old 2.0 implicitly claimed the master
#               consumed only 6.7% of the cycle, which nothing justified.
#   -min 0.3  = minimum clock-to-Q of a synchronous master in this PDK. The old
#               2.0 was ~1.7 ns MORE generous to hold than any real master, and
#               was masking a genuine I/O hold problem.
#
# This is expected to make reported hold WORSE, not better. That is the point:
# the 55 violations in canonical_v4_restore were measured against an input delay
# no master would honour. See docs/DEBUG_JOURNAL.md D-012.
set_input_delay -max 6.0 -clock clk [get_ports {s_awaddr[*] s_awvalid s_wdata[*] s_wvalid s_bready s_araddr[*] s_arvalid s_rready}]
set_input_delay -min 0.3 -clock clk [get_ports {s_awaddr[*] s_awvalid s_wdata[*] s_wvalid s_bready s_araddr[*] s_arvalid s_rready}]

# Outputs: -min 0.0 asserts no external hold requirement, the neutral assumption
# when no receiver is specified. It is the relaxed direction, so it cannot create
# new output hold violations.
set_output_delay -max 6.0 -clock clk [all_outputs]
set_output_delay -min 0.0 -clock clk [all_outputs]

# Reset: asynchronous input, synchronized by the 2-FF rst_sync before use.
# Port-based so it survives hierarchy flattening.
# rst: same input budget as the AXI inputs. Assertion is asynchronous (u_rst_sync SET_B), release is synchronized,
# so the false path below stays; the delay only makes check_timing see every input constrained.
set_input_delay -max 6.0 -clock clk [get_ports rst]
set_input_delay -min 0.3 -clock clk [get_ports rst]
set_false_path -from [get_ports rst]

# sdc_assert.tcl MUST be sourced before the first assert_nonempty call.
# It was below it (line 166 vs 143) after the reset-tree block was inserted,
# which would have aborted every OpenROAD step with
#   invalid command name "assert_nonempty"
# -- the same failure class as the set_dont_touch line that halted
# cts16_ablation at step 12 of 75.
# assert_nonempty: fail the run if a constraint's collection binds to zero
# objects (REF-02: three exceptions once matched nothing for a whole run).
# Defined inline so the SDC has no file dependency: OpenSTA's read_sdc leaves
# [info script] empty, so a path relative to this file cannot be resolved.
proc assert_nonempty {coll name} {
    set n [llength $coll]
    if {$n == 0} { error "SDC FAIL: '$name' matched 0 objects - constraint has no effect" }
    puts "SDC OK: '$name' matched $n objects"
}

# ---------------------------------------------------------------------------
# CORRECTED 2026-09-08 -- THE BLOCK BELOW IS BASED ON A FALSE PREMISE AND THE
# set_max_delay IT PROPOSES IS DROPPED, NOT DEFERRED.
#
# It claims set_false_path -from [get_ports rst] "silently untimed the
# synchronous DEASSERT path through the buffers." It did not.
#   rst_synced / rst_conv / rst_axi appear on 887 lines of the 1,000 reported
#   setup paths in 44-openroad-stamidpnr-3/max.rpt. The tree is timed.
#   Worst path traversing rst_conv: slack +23.325 ns (MET).
#   rst_synced is never a Startpoint -- the false path correctly kills only the
#   asynchronous arc from the rst PORT through u_rst_sync's async set. Paths
#   sourced at sync_ff[1]'s Q launch from a clocked flop like any other.
#
# It also assumes a reset-removal check exists to bound. None does.
#   sky130_fd_sc_hd has no reset flop. Synthesis mapped 2,510 dfxtp_2 and
#   2 dfstp_2 (06-yosys-synthesis/reports/stat.rpt). dfxtp_2 has NO reset pin.
#   CORRECTION 2026-09-29 (N1): sky130_fd_sc_hd does have reset flops (dfrtp_1/2/4, dfstp_1/2/4); this design
#   uses none outside u_rst_sync. Post-PnR the 2 synchronizer flops are dfstp_1. Evidence docs/evidence/reset_sync_n1_2026-09-29.
#   Every synchronous reset became a mux on the data path -- rst_conv appears
#   at 123 sites as .A/.B/.B1 inputs to and2/nor2/a21o cells. Recovery and
#   removal apply to async set/reset pins; there are none.
#
# And the proposed constraint would measure nothing. All seven surviving
# u_rstbuf_* take .A(rst_synced) -- the same net. set_max_delay from that net
# to its own loads bounds one wire segment already inside a timed path. It
# would bind, report a number, and the number would not be reset skew.
#
# What IS still unverified is the buffer SIZING (buf_16 on rst_conv vs buf_4
# elsewhere), chosen by fanout inspection. docs/RESET_TREE.md section
# "Sizing evidence" names the three measurements that would settle it.
#
# Original entry follows, retained for the record.
# RESET TREE TIMING (defect 10). RESET_TREE.md documents a nine-domain manual
# buffer split whose skew "was never constrained or measured." This is why it
# could not be: set_false_path -from [get_ports rst] above removes recovery and
# removal arcs on all 2,511 flops, so STA never examined the tree at all. The
# false path remains correct for the ASYNCHRONOUS ASSERT -- rst is genuinely
# async and is synchronised by u_rst_sync before use -- but it also silently
# untimed the synchronous DEASSERT path through the buffers.
#
# Bounded here instead. Endpoints chosen for stability under
# SYNTH_HIERARCHY_MODE=flatten + SYNTH_AUTONAME=false:
#   - rst_synced is a NET and survives flattening (netlist line 20608, driven
#     by the .Q of the second synchroniser flop)
#   - u_rstbuf_* are EXPLICITLY INSTANTIATED cells and keep their RTL names
#     verbatim -- verified in
#     pnr/openlane/runs/canonical_v4_restore/06-yosys-synthesis/mnist_cnn_top.nl.v
# Do NOT anchor on the synchroniser flop instance: yosys named it _40325_, an
# auto-generated identifier that is not stable across synthesis runs. That is
# the same failure mode that killed three of four exceptions in the v1 SDC --
# see docs/artifacts/03_constraint_audit.md.
#
# 2.0 ns on a 30 ns period is a skew BOUND, not a delay target: wide enough that
# no realistic buffer delay violates it, narrow enough that a pathological
# placement does. The number is a starting bound, not a derived requirement.
# The first run's reported slack is the measurement RESET_TREE.md says was
# never taken.
#
# u_rstbuf_featbuf was deleted 2026-08-26: feature_buffer.v contains only
# `wire rst_unused = rst;` so that branch had no load. Eight domains remain.
# DISABLED 2026-08-27: 'unsupported object type Net' at STAPrePNR.
# set_max_delay takes pins/ports/clocks, not nets. Also u_rstbuf_imgbuf
# was optimised away -- rst_imgbuf has no load on the sram line.
# See D-023. Re-enable once endpoints are corrected.
# set_max_delay 2.0 -from [get_nets rst_synced] -to [get_pins {
#     u_rstbuf_axi/A
#     u_rstbuf_fsm/A
#     u_rstbuf_bload/A
#     u_rstbuf_imgbuf/A
#     u_rstbuf_conv/A
#     u_rstbuf_pooltot/A
#     u_rstbuf_maxpool/A
#     u_rstbuf_fc/A
# }]
#
# assert_nonempty [get_pins {
#     u_rstbuf_axi/A u_rstbuf_fsm/A u_rstbuf_bload/A u_rstbuf_imgbuf/A
#     u_rstbuf_conv/A u_rstbuf_pooltot/A u_rstbuf_maxpool/A u_rstbuf_fc/A
# }] "reset tree buffer inputs"

# ---------------------------------------------------------------------------
# SDC EFFICACY GATE (artifact 03_constraint_audit.md).
#
# scripts/sdc_assert.tcl defines assert_nonempty, which raises a Tcl error if a
# collection resolves to zero objects. Three of four exceptions in the v1 SDC
# bound to nothing for an entire run and warned at every OpenROAD invocation
# across all 75 steps; nothing failed and nothing noticed. This is what stops
# that recurring.
#
# Unlike set_dont_touch (see the block at the foot of this file), assert_nonempty
# uses only llength and error -- both core Tcl -- so it is safe in standalone
# OpenSTA (OpenROAD.STAPrePNR shells out to 'sta -no_splash -exit') as well as
# in every OpenROAD step. No [info commands] guard is needed.
#
# UNVERIFIED: whether a Tcl error raised inside a sourced SDC aborts the OpenLane
# step or is swallowed into a warning. The first run settles it. If it warns
# rather than fails, this gate is itself a gate that does not gate -- the exact
# failure class it was written to prevent -- and that is worth recording.
assert_nonempty [get_ports rst] "false_path rst port"
assert_nonempty [all_inputs]    "all_inputs (driving cell)"
assert_nonempty [all_outputs]   "all_outputs (output delay + load)"

# NOTE 2026-09-06: [all_inputs] is a port collection with no clock exclusion,
# so this applies an inv_2 driver to the clk port as well as the 46 data
# inputs -- every OpenROAD log reports "all_inputs (driving cell) matched 47
# objects", and 47 = 46 data + clk. Combined with "No information on clock
# propagation in input SDC file -- propagating all clocks", the clock root
# arrival is modelled by a standard-cell drive with no explicit source
# latency. Not changed: doing so alters every timing number in the project
# and no run exists with it excluded. To exclude:
#   set_driving_cell ... [remove_from_collection [all_inputs] [get_ports clk]]
# 2026-09-28 (LIM-20): clk is driven by a clock source, not a logic inverter. Run so_4187da2 showed the inv_2 model on clk
# driving 1,726 um to the clock root at 1.05 ns slew. clk now gets the same 0.15 ns edge as set_clock_transition.
set_driving_cell -lib_cell sky130_fd_sc_hd__inv_2 -pin Y [all_inputs -no_clocks]
set_input_transition 0.15 [get_ports clk]
set_load 0.05 [all_outputs]

set_max_transition 0.75 [current_design]
set_max_fanout     16   [current_design]

# 2026-09-29 (N2): full OCV derate, the same form as OpenLane base.sdc: clock and data paths, cell and net delays.
# The previous "-cell_delay -data" form left clock-tree and wire OCV unmodelled. Measured on run 8 at all 9 corners
# (docs/evidence/sdc_derate_n2_2026-09-29): worst setup 1.134 -> 0.970 ns, worst hold 0.657 -> 0.562 ns, TNS 0. CRPR on (same_pin).
set_timing_derate -early 0.95
set_timing_derate -late  1.05

# ---------------------------------------------------------------------------
# Manual buffer trees: protect sizing, not just existence.
#
# DESIGN_REPAIR_REMOVE_BUFFERS=false prevented DELETION but not RESIZING.
# Evidence, canonical_v6_rszcorners DEF (53-odb-cellfrequencytables):
#   10 of 12 hand-instantiated buffers were re-sized by the resizer.
#   u_rstbuf_conv  buf_16 -> buf_8   (the one RESET_TREE.md sizes up for the
#                                     heaviest fanout - now weaker than
#                                     u_rstbuf_axi, which became clkbuf_16)
#   u_cbsbuf_a     buf_16 -> buf_1   (16x drive reduction)
#   u_rstbuf_{featbuf,imgbuf,pooltot} buf_4 -> buf_1
#   clkbuf_* cells appeared on reset nets (axi, bload, maxpool)
# The domain SPLIT survived; the SIZING did not. RESET_TREE.md predicted this
# ("repair_design treats it like any other net") - the missing piece was that
# a documented intent with no constraint is not an instruction to the tool.
#
# GUARD HISTORY (why this block is commented out, not live):
# set_dont_touch is an OpenROAD resizer command. OpenROAD.STAPrePNR shells out
# to standalone OpenSTA ('sta -no_splash -exit'), which does not define it, and
# the step aborted with
#   Error: constraints.sdc, 123 invalid command name "set_dont_touch"
# An [info commands] test was then added to skip it in pure-STA steps. That was
# still wrong: with the mark live during OpenROAD.GlobalPlacement, which runs
# -timing_driven and invokes the resizer to reweight nets (GPL-0100), the
# resizer raised
#   [ODB-0370] Attempt to disconnect iterm of dont_touch instance u_cbsbuf_b
# and aborted gpl.tcl (sram_v4 step 27). set_dont_touch is a tool directive, not
# a timing constraint, and an SDC sourced by every step is the wrong place for it.
#
# RESOLVED 2026-08-26 -- CORRECTED 2026-09-06: this was recorded as done and
# was NOT applied. RSZ_DONT_TOUCH_LIST was `null` in pnr/openlane/config.json
# and in all 28 runs on disk until 2026-09-06, so the ten instances were
# unprotected in every run, including canonical_v6_rszcorners where 10 of 12
# hand-instantiated buffers were resized. Populated 2026-09-06 with the ten
# cells that survive into the netlist (verified by grep against
# RUN_2026-08-29_00-51-54/06-yosys-synthesis/mnist_cnn_top.nl.v; u_rstbuf_imgbuf
# is present in RTL but optimised away, u_rstbuf_featbuf deleted 2026-08-26).
# No run has yet been made with the key populated.
#
# Original entry follows.
# RESOLVED 2026-08-26: the ten surviving instances are now listed in
# RSZ_DONT_TOUCH_LIST in pnr/openlane/config.json, which OpenLane applies to
# resizer steps ONLY. That key was present and null in every run on disk, which
# is why canonical_v6_rszcorners shows 10 of 12 buffers resized -- the protection
# existed in neither the SDC nor the config. u_rstbuf_imgbuf and u_rstbuf_featbuf
# are absent from the list: both were optimised away once image_buffer and
# feature_buffer became SRAM wrappers accepting rst and ignoring it (each
# contains only 'wire rst_unused = rst;'), leaving those two nets with no load.
#
# VERIFY the key survived into the run:
#   python3 scripts/flow_guard.py --post pnr/openlane/runs/<tag>
# then confirm the sizes held:
#   grep -c 'buf_16' pnr/openlane/runs/<tag>/53-odb-cellfrequencytables/*.def
#
# if {[llength [info commands set_dont_touch]]} {
#     set_dont_touch [get_cells {...}]
# }
```

## syn/constraints_pnr.sdc

sha256 before: dbaf7d4eb5c58332fcfa96f2ecc540707ec1941fcdb17bb41b1c04b3018d8465
sha256 after:  179c0972d97c3b01aac9fc1f86a2f248c67850511c2dfa1c201f5aab4c6e877c

```tcl
# constraints.sdc - sky130 timing constraints - THE canonical SDC
#
# Roadmap-v3 item 0E, resolved 2026-08-12. There were two SDC files: config.json
# pointed at this one (v1 content) while the audited, corrected file was
# constraints_v2.sdc, which NO run ever used. Two constraint files with
# different clock periods, one of them dead, is a provenance defect in itself.
# v2's content is adopted here and constraints_v2.sdc is retired. There is now
# exactly one SDC. (v2 is recoverable from git history if ever needed.)
#
# CHANGELOG vs v1 (audited 2026-08-10 against baseline_v3 STA warnings; adopted
# 2026-08-12 after confirming the removed exceptions were inert - see below):
#   - REMOVED  set_false_path -through u_rst_sync/sync_ff[0]
#              Hierarchical name destroyed by SYNTH_HIERARCHY_MODE=flatten.
#              The port-based reset exception below survives flattening and is
#              what actually covers the reset tree; it was already present in v1
#              alongside this one, so nothing is lost.
#   - REMOVED  2x set_multicycle_path s1_weight -> s3_acc
#              No such path exists. rtl/mac/mac_unit.v has TWO register stages:
#              s1_weight (:32) -> s2_product <= s1_weight*s1_act (:34) ->
#              s3_acc <= s3_acc + s2_product (:38). No path both starts at
#              s1_weight and ends at s3_acc, so the exception matched nothing.
#              The MAC is fully pipelined at 1 result/cycle and needs no MCP.
#   - ADDED    set_driving_cell on all inputs (v1 assumed ideal drivers). This
#              is the ONLY substantive timing change in this file - it makes
#              input paths harder, not easier.
#   - REMOVED  rst from set_input_delay: rst is asynchronous and already carries
#              set_false_path -from [get_ports rst]; an input delay on it
#              constrains a path that is not timed.
#   Net effect: 132 STA warnings -> 0. Timing becomes MORE constrained, not less.
#
# THE REMOVED EXCEPTIONS WERE PROVEN INERT, not merely believed to be.
# canonical_v2 ran with v1 (all three exceptions present) and its own
# warning.log reports them matching zero objects:
#     [STA-0361] net 'u_rst_sync/sync_ff[0]' not found.      x78
#     [STA-0471] no valid objects specified for -from.       x156
#     [STA-0473] no valid objects specified for -to.         x156
#     [STA-0472] no valid objects specified for -through     x78
# So canonical_v2's +4.909 ns worst setup slack was measured with these
# exceptions present but contributing nothing. Removing them cannot move
# timing. See docs/DEBUG_JOURNAL.md D-008.
#
# CLOCK PERIOD - 30 ns. CLOCK_PERIOD in pnr/openlane/config.json and
# create_clock here are independent and MUST be edited in lockstep. They agree
# at 30 ns. Chosen on evidence: canonical_v2 closed at 30 ns with worst setup
# slack +4.909 ns and worst hold slack +0.093 ns at max_ss_100C_1v60
# (55-openroad-stapostpnr/max_ss_100C_1v60/{max,min}.rpt, 1000 paths each).
# 32 ns was NOT adopted because it is unproven: sweep_32ns never finished - no
# final/metrics.json, and its log stops mid detailed-route at "70% with 9060
# violations".
#   Caveat worth carrying: baseline_v3b, also at 30 ns and also on v1, reports
#   setup WNS -0.535 / hold WNS -0.160 at max_ss. It differs from canonical_v2
#   by using honest macro views (a2b9443). 30 ns is therefore demonstrated to
#   close on canonical_v2's macro views and demonstrated NOT to close on
#   baseline_v3b's. Do not quote a closure claim without naming the run.
#
#   SUPERSEDED 2026-08-26: both runs cited above belong to the RETIRED canonical
#   line (docs/RETIRED_CANONICAL.md). Their macros are hand-generated abstracts
#   understating real sky130 SRAM area by 7.25x. The 30 ns period is carried
#   forward into the sram line unchanged, but NO closure claim from either run
#   transfers. The sram line signs off at three tt corners only, because
#   sky130_sram_macros ships one Liberty (TT_1p8V_25C).
#
# mnist_cnn_top.v hand-instantiates sky130 buf_4/buf_16 for the reset tree
# and conv_bank_sel, and DESIGN_REPAIR_REMOVE_BUFFERS is false in config.json to
# protect them. Those INSTANCES are deliberate; the SDC exceptions removed above
# were not protecting them (see the warning counts). The port-based reset
# exception below is what covers that tree.

# ---------------------------------------------------------------------------
# CLOCK PERIOD DERIVATION -- added 2026-09-06.
#
# The 30 ns period was inherited, not derived. Its only justification on record
# was canonical_v2's +4.909 ns worst slack at max_ss_100C_1v60 -- a run whose
# three macros had EXTRA_LIBS: None, so ~23 KB of memory contributed no timing
# arcs at all. That number cannot support a period.
#
# Derived here from the current design's own worst path.
# Source: RUN_2026-08-29_00-51-54/44-openroad-stamidpnr-3/max.rpt, nom_tt.
#
# BINDING PATH -- 144 of 1000 reported paths are SRAM-launched half-cycle, and
# all 7 worst paths (slack 7.258 to 7.306 ns) start at
# u_feat_buf.g_sram[3].u_sram. The 8th path jumps to 8.327 ns. The OpenRAM read
# port launches on the FALLING edge -- confirmed in the Liberty and in
# rtl/sram_models/, where the array is accessed on negedge -- so every feature
# buffer read gets HALF the clock period, not the full period.
#
#   launch    15.000  falling edge
#           +  1.607  clock insertion to g_sram[3]/clk1       -> 16.607
#           +  0.577  SRAM clk1 -> dout1[1]                   -> 17.183
#           +  1.693  11 repair buffers on u_feat_buf.dout1_bus[25]
#           +  0.723  mux4_2 _37509_ (the 8:1 bank output mux)
#           +  4.561  ~22 logic stages to _57194_/D           -> 24.161
#   capture   30.000  rising edge
#           +  2.028  clock insertion                         -> 32.028
#           -  0.500  clock uncertainty                       -> 31.528
#           -  0.110  library setup                           -> 31.418
#   slack = +7.258 ns
#
#   data path, SRAM output to endpoint D:  7.554 ns
#   usable half-cycle window:              15.000 - 1.607 + 2.028 = 15.421 ns
#   occupancy:                             49.0 %
#
# MINIMUM SUPPORTED PERIOD at nom_tt:
#   T/2 - 1.607 + 2.028 - 0.500 - 0.110 >= 7.554
#   T >= 15.49 ns
#
# The design runs at 30 ns, 1.94x that. The margin is NOT spare capacity:
#   - Only nom_tt / min_tt / max_tt can be evaluated. sky130_sram_macros ships
#     one Liberty file, TT_1p8V_25C, so ss and ff do not exist for the macros.
#   - On the retired canonical line, which had 9 corners, the tt-to-ss setup
#     spread consumed 14.8 ns of the 30 ns budget (baseline_v3b: +14.30 at
#     max_tt, -0.53 at max_ss). Applying that spread to 15.49 ns gives a
#     negative result.
#   - 30 ns is therefore retained, and is defensible as headroom against an
#     UNMEASURABLE corner rather than as a characterised operating point.
#
# What would make it a characterised point: an ss Liberty for the SRAM, or a
# frequency sweep. Neither exists. 27 of 28 runs are at 30 ns; sweep_32ns is
# the only other point and it never finished.
# ---------------------------------------------------------------------------
create_clock -name clk -period 19 [get_ports clk]

set_clock_uncertainty -setup 0.5  [get_clocks clk]
set_clock_uncertainty -hold  0.25 [get_clocks clk]
set_clock_transition  0.15        [get_clocks clk]

# I/O delays: split -min/-max (D-012). A single 2.0 served BOTH checks, which
# silently over-constrained setup and under-constrained hold. The -min value is
# the hold-critical one: it asserts the earliest the master's output can change
# after the clock edge, and hold slack moves 1:1 with it.
#
#   -max 6.0  = 20% of the 30 ns period. A conventional budget for a cross-block
#               or off-chip master. The old 2.0 implicitly claimed the master
#               consumed only 6.7% of the cycle, which nothing justified.
#   -min 0.3  = minimum clock-to-Q of a synchronous master in this PDK. The old
#               2.0 was ~1.7 ns MORE generous to hold than any real master, and
#               was masking a genuine I/O hold problem.
#
# This is expected to make reported hold WORSE, not better. That is the point:
# the 55 violations in canonical_v4_restore were measured against an input delay
# no master would honour. See docs/DEBUG_JOURNAL.md D-012.
set_input_delay -max 6.0 -clock clk [get_ports {s_awaddr[*] s_awvalid s_wdata[*] s_wvalid s_bready s_araddr[*] s_arvalid s_rready}]
set_input_delay -min 0.3 -clock clk [get_ports {s_awaddr[*] s_awvalid s_wdata[*] s_wvalid s_bready s_araddr[*] s_arvalid s_rready}]

# Outputs: -min 0.0 asserts no external hold requirement, the neutral assumption
# when no receiver is specified. It is the relaxed direction, so it cannot create
# new output hold violations.
set_output_delay -max 6.0 -clock clk [all_outputs]
set_output_delay -min 0.0 -clock clk [all_outputs]

# Reset: asynchronous input, synchronized by the 2-FF rst_sync before use.
# Port-based so it survives hierarchy flattening.
# rst: same input budget as the AXI inputs. Assertion is asynchronous (u_rst_sync SET_B), release is synchronized,
# so the false path below stays; the delay only makes check_timing see every input constrained.
set_input_delay -max 6.0 -clock clk [get_ports rst]
set_input_delay -min 0.3 -clock clk [get_ports rst]
set_false_path -from [get_ports rst]

# sdc_assert.tcl MUST be sourced before the first assert_nonempty call.
# It was below it (line 166 vs 143) after the reset-tree block was inserted,
# which would have aborted every OpenROAD step with
#   invalid command name "assert_nonempty"
# -- the same failure class as the set_dont_touch line that halted
# cts16_ablation at step 12 of 75.
# assert_nonempty: fail the run if a constraint's collection binds to zero
# objects (REF-02: three exceptions once matched nothing for a whole run).
# Defined inline so the SDC has no file dependency: OpenSTA's read_sdc leaves
# [info script] empty, so a path relative to this file cannot be resolved.
proc assert_nonempty {coll name} {
    set n [llength $coll]
    if {$n == 0} { error "SDC FAIL: '$name' matched 0 objects - constraint has no effect" }
    puts "SDC OK: '$name' matched $n objects"
}

# ---------------------------------------------------------------------------
# CORRECTED 2026-09-08 -- THE BLOCK BELOW IS BASED ON A FALSE PREMISE AND THE
# set_max_delay IT PROPOSES IS DROPPED, NOT DEFERRED.
#
# It claims set_false_path -from [get_ports rst] "silently untimed the
# synchronous DEASSERT path through the buffers." It did not.
#   rst_synced / rst_conv / rst_axi appear on 887 lines of the 1,000 reported
#   setup paths in 44-openroad-stamidpnr-3/max.rpt. The tree is timed.
#   Worst path traversing rst_conv: slack +23.325 ns (MET).
#   rst_synced is never a Startpoint -- the false path correctly kills only the
#   asynchronous arc from the rst PORT through u_rst_sync's async set. Paths
#   sourced at sync_ff[1]'s Q launch from a clocked flop like any other.
#
# It also assumes a reset-removal check exists to bound. None does.
#   sky130_fd_sc_hd has no reset flop. Synthesis mapped 2,510 dfxtp_2 and
#   2 dfstp_2 (06-yosys-synthesis/reports/stat.rpt). dfxtp_2 has NO reset pin.
#   CORRECTION 2026-09-29 (N1): sky130_fd_sc_hd does have reset flops (dfrtp_1/2/4, dfstp_1/2/4); this design
#   uses none outside u_rst_sync. Post-PnR the 2 synchronizer flops are dfstp_1. Evidence docs/evidence/reset_sync_n1_2026-09-29.
#   Every synchronous reset became a mux on the data path -- rst_conv appears
#   at 123 sites as .A/.B/.B1 inputs to and2/nor2/a21o cells. Recovery and
#   removal apply to async set/reset pins; there are none.
#
# And the proposed constraint would measure nothing. All seven surviving
# u_rstbuf_* take .A(rst_synced) -- the same net. set_max_delay from that net
# to its own loads bounds one wire segment already inside a timed path. It
# would bind, report a number, and the number would not be reset skew.
#
# What IS still unverified is the buffer SIZING (buf_16 on rst_conv vs buf_4
# elsewhere), chosen by fanout inspection. docs/RESET_TREE.md section
# "Sizing evidence" names the three measurements that would settle it.
#
# Original entry follows, retained for the record.
# RESET TREE TIMING (defect 10). RESET_TREE.md documents a nine-domain manual
# buffer split whose skew "was never constrained or measured." This is why it
# could not be: set_false_path -from [get_ports rst] above removes recovery and
# removal arcs on all 2,511 flops, so STA never examined the tree at all. The
# false path remains correct for the ASYNCHRONOUS ASSERT -- rst is genuinely
# async and is synchronised by u_rst_sync before use -- but it also silently
# untimed the synchronous DEASSERT path through the buffers.
#
# Bounded here instead. Endpoints chosen for stability under
# SYNTH_HIERARCHY_MODE=flatten + SYNTH_AUTONAME=false:
#   - rst_synced is a NET and survives flattening (netlist line 20608, driven
#     by the .Q of the second synchroniser flop)
#   - u_rstbuf_* are EXPLICITLY INSTANTIATED cells and keep their RTL names
#     verbatim -- verified in
#     pnr/openlane/runs/canonical_v4_restore/06-yosys-synthesis/mnist_cnn_top.nl.v
# Do NOT anchor on the synchroniser flop instance: yosys named it _40325_, an
# auto-generated identifier that is not stable across synthesis runs. That is
# the same failure mode that killed three of four exceptions in the v1 SDC --
# see docs/artifacts/03_constraint_audit.md.
#
# 2.0 ns on a 30 ns period is a skew BOUND, not a delay target: wide enough that
# no realistic buffer delay violates it, narrow enough that a pathological
# placement does. The number is a starting bound, not a derived requirement.
# The first run's reported slack is the measurement RESET_TREE.md says was
# never taken.
#
# u_rstbuf_featbuf was deleted 2026-08-26: feature_buffer.v contains only
# `wire rst_unused = rst;` so that branch had no load. Eight domains remain.
# DISABLED 2026-08-27: 'unsupported object type Net' at STAPrePNR.
# set_max_delay takes pins/ports/clocks, not nets. Also u_rstbuf_imgbuf
# was optimised away -- rst_imgbuf has no load on the sram line.
# See D-023. Re-enable once endpoints are corrected.
# set_max_delay 2.0 -from [get_nets rst_synced] -to [get_pins {
#     u_rstbuf_axi/A
#     u_rstbuf_fsm/A
#     u_rstbuf_bload/A
#     u_rstbuf_imgbuf/A
#     u_rstbuf_conv/A
#     u_rstbuf_pooltot/A
#     u_rstbuf_maxpool/A
#     u_rstbuf_fc/A
# }]
#
# assert_nonempty [get_pins {
#     u_rstbuf_axi/A u_rstbuf_fsm/A u_rstbuf_bload/A u_rstbuf_imgbuf/A
#     u_rstbuf_conv/A u_rstbuf_pooltot/A u_rstbuf_maxpool/A u_rstbuf_fc/A
# }] "reset tree buffer inputs"

# ---------------------------------------------------------------------------
# SDC EFFICACY GATE (artifact 03_constraint_audit.md).
#
# scripts/sdc_assert.tcl defines assert_nonempty, which raises a Tcl error if a
# collection resolves to zero objects. Three of four exceptions in the v1 SDC
# bound to nothing for an entire run and warned at every OpenROAD invocation
# across all 75 steps; nothing failed and nothing noticed. This is what stops
# that recurring.
#
# Unlike set_dont_touch (see the block at the foot of this file), assert_nonempty
# uses only llength and error -- both core Tcl -- so it is safe in standalone
# OpenSTA (OpenROAD.STAPrePNR shells out to 'sta -no_splash -exit') as well as
# in every OpenROAD step. No [info commands] guard is needed.
#
# UNVERIFIED: whether a Tcl error raised inside a sourced SDC aborts the OpenLane
# step or is swallowed into a warning. The first run settles it. If it warns
# rather than fails, this gate is itself a gate that does not gate -- the exact
# failure class it was written to prevent -- and that is worth recording.
assert_nonempty [get_ports rst] "false_path rst port"
assert_nonempty [all_inputs]    "all_inputs (driving cell)"
assert_nonempty [all_outputs]   "all_outputs (output delay + load)"

# NOTE 2026-09-06: [all_inputs] is a port collection with no clock exclusion,
# so this applies an inv_2 driver to the clk port as well as the 46 data
# inputs -- every OpenROAD log reports "all_inputs (driving cell) matched 47
# objects", and 47 = 46 data + clk. Combined with "No information on clock
# propagation in input SDC file -- propagating all clocks", the clock root
# arrival is modelled by a standard-cell drive with no explicit source
# latency. Not changed: doing so alters every timing number in the project
# and no run exists with it excluded. To exclude:
#   set_driving_cell ... [remove_from_collection [all_inputs] [get_ports clk]]
# 2026-09-28 (LIM-20): clk is driven by a clock source, not a logic inverter. Run so_4187da2 showed the inv_2 model on clk
# driving 1,726 um to the clock root at 1.05 ns slew. clk now gets the same 0.15 ns edge as set_clock_transition.
set_driving_cell -lib_cell sky130_fd_sc_hd__inv_2 -pin Y [all_inputs -no_clocks]
set_input_transition 0.15 [get_ports clk]
set_load 0.05 [all_outputs]

# 2026-09-29 (R1, run 9 so_ece31ee): PnR-only limits below signoff. Run 9 ended with 2 ss slew nets (nor4_1 0.822 ns, a2111oi_1 0.750 ns
# vs 0.75) that met the pre-route target and crossed it after detailed routing, and 1 fanout net at 17 (12 logic loads + 5 antenna diodes).
# PnR 0.6 ns and fanout 10 leave room for routed wire and post-repair diodes; the signoff SDC keeps 0.75 ns and 16.
set_max_transition 0.6 [current_design]
set_max_fanout     10   [current_design]   ;# PnR only (LIM-20, LIM-22, R1): room for up to 6 antenna diodes added after repair; signoff SDC keeps 16

# 2026-09-29 (N2): full OCV derate, the same form as OpenLane base.sdc: clock and data paths, cell and net delays.
# The previous "-cell_delay -data" form left clock-tree and wire OCV unmodelled. Measured on run 8 at all 9 corners
# (docs/evidence/sdc_derate_n2_2026-09-29): worst setup 1.134 -> 0.970 ns, worst hold 0.657 -> 0.562 ns, TNS 0. CRPR on (same_pin).
set_timing_derate -early 0.95
set_timing_derate -late  1.05

# ---------------------------------------------------------------------------
# Manual buffer trees: protect sizing, not just existence.
#
# DESIGN_REPAIR_REMOVE_BUFFERS=false prevented DELETION but not RESIZING.
# Evidence, canonical_v6_rszcorners DEF (53-odb-cellfrequencytables):
#   10 of 12 hand-instantiated buffers were re-sized by the resizer.
#   u_rstbuf_conv  buf_16 -> buf_8   (the one RESET_TREE.md sizes up for the
#                                     heaviest fanout - now weaker than
#                                     u_rstbuf_axi, which became clkbuf_16)
#   u_cbsbuf_a     buf_16 -> buf_1   (16x drive reduction)
#   u_rstbuf_{featbuf,imgbuf,pooltot} buf_4 -> buf_1
#   clkbuf_* cells appeared on reset nets (axi, bload, maxpool)
# The domain SPLIT survived; the SIZING did not. RESET_TREE.md predicted this
# ("repair_design treats it like any other net") - the missing piece was that
# a documented intent with no constraint is not an instruction to the tool.
#
# GUARD HISTORY (why this block is commented out, not live):
# set_dont_touch is an OpenROAD resizer command. OpenROAD.STAPrePNR shells out
# to standalone OpenSTA ('sta -no_splash -exit'), which does not define it, and
# the step aborted with
#   Error: constraints.sdc, 123 invalid command name "set_dont_touch"
# An [info commands] test was then added to skip it in pure-STA steps. That was
# still wrong: with the mark live during OpenROAD.GlobalPlacement, which runs
# -timing_driven and invokes the resizer to reweight nets (GPL-0100), the
# resizer raised
#   [ODB-0370] Attempt to disconnect iterm of dont_touch instance u_cbsbuf_b
# and aborted gpl.tcl (sram_v4 step 27). set_dont_touch is a tool directive, not
# a timing constraint, and an SDC sourced by every step is the wrong place for it.
#
# RESOLVED 2026-08-26 -- CORRECTED 2026-09-06: this was recorded as done and
# was NOT applied. RSZ_DONT_TOUCH_LIST was `null` in pnr/openlane/config.json
# and in all 28 runs on disk until 2026-09-06, so the ten instances were
# unprotected in every run, including canonical_v6_rszcorners where 10 of 12
# hand-instantiated buffers were resized. Populated 2026-09-06 with the ten
# cells that survive into the netlist (verified by grep against
# RUN_2026-08-29_00-51-54/06-yosys-synthesis/mnist_cnn_top.nl.v; u_rstbuf_imgbuf
# is present in RTL but optimised away, u_rstbuf_featbuf deleted 2026-08-26).
# No run has yet been made with the key populated.
#
# Original entry follows.
# RESOLVED 2026-08-26: the ten surviving instances are now listed in
# RSZ_DONT_TOUCH_LIST in pnr/openlane/config.json, which OpenLane applies to
# resizer steps ONLY. That key was present and null in every run on disk, which
# is why canonical_v6_rszcorners shows 10 of 12 buffers resized -- the protection
# existed in neither the SDC nor the config. u_rstbuf_imgbuf and u_rstbuf_featbuf
# are absent from the list: both were optimised away once image_buffer and
# feature_buffer became SRAM wrappers accepting rst and ignoring it (each
# contains only 'wire rst_unused = rst;'), leaving those two nets with no load.
#
# VERIFY the key survived into the run:
#   python3 scripts/flow_guard.py --post pnr/openlane/runs/<tag>
# then confirm the sizes held:
#   grep -c 'buf_16' pnr/openlane/runs/<tag>/53-odb-cellfrequencytables/*.def
#
# if {[llength [info commands set_dont_touch]]} {
#     set_dont_touch [get_cells {...}]
# }
```
