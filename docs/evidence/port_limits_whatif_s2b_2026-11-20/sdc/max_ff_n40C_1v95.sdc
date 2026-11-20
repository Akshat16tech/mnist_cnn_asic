# Period-sweep copy of syn/constraints.sdc at 15.5 ns; only the two create_clock periods differ.
# constraints.sdc: signoff SDC for mnist_cnn_top (SIGNOFF_SDC_FILE in pnr/openlane/config.json).
# syn/constraints_pnr.sdc is the PnR copy (PNR_SDC_FILE). The two differ only in
# set_max_transition and set_max_fanout.
# Why each value: docs/CONSTRAINTS.md. Full text of this file before 2026-10-08: docs/history/SDC_HISTORY.md.

# Clock: 19 ns, chosen from the period sweep at 18, 19 and 20 ns (docs/evidence/period_sweep_2026-10-08)
# and signed off on p63_19ns_eco. CLOCK_PERIOD in pnr/openlane/config.json must match.
create_clock -name clk -period 15.5 [get_ports clk]
set_clock_uncertainty -setup 0.5  [get_clocks clk]
set_clock_uncertainty -hold  0.25 [get_clocks clk]
set_clock_transition  0.15        [get_clocks clk]

# AXI inputs: -max 6.0 ns, a cross-block budget kept from the 30 ns design (20 percent there,
# 31.6 percent of 19 ns); input paths are the worst setup group at 19 ns.
# -min 0.3 ns: the earliest a synchronous master output can change (DEBUG_JOURNAL D-012).
# The AXI master is clocked by its own copy of clk, modelled as vclk_host: same 19 ns period,
# with the insertion measured on p90_19ns_ring_c40h10_ant as source latency, 0.9155 ns early
# (earliest flop clock, min_ff) and 3.2996 ns late (latest, max_ss). At all 9 corners this gives
# the same input slacks as adding those numbers to the input delays on clk (D-077).
create_clock -name vclk_host -period 15.5
set_clock_latency -source -early 1.0383 [get_clocks vclk_host]
set_clock_latency -source -late  1.4261 [get_clocks vclk_host]
set_input_delay -max 0.2495 -clock vclk_host [get_ports {s_awaddr[*] s_awvalid s_wdata[*] s_wvalid s_bready s_araddr[*] s_arvalid s_rready}]
set_input_delay -min 0.2337 -clock vclk_host [get_ports {s_awaddr[*] s_awvalid s_wdata[*] s_wvalid s_bready s_araddr[*] s_arvalid s_rready}]

# Outputs: -max 6.0 ns; -min 0.0 asserts no external hold requirement.
set_output_delay -max 0.1011 -clock vclk_host [all_outputs]
set_output_delay -min 0.0232 -clock vclk_host [all_outputs]

# rst: asserted asynchronously (u_rst_sync set pin), released through the 2-flop synchronizer.
# It carries the same input delays as the AXI inputs so every input is constrained, and a
# false path because the asynchronous arc is not a timing path.
set_input_delay -max 6.0 -clock clk [get_ports rst]
set_input_delay -min 0.3 -clock clk [get_ports rst]
set_false_path -from [get_ports rst]

# assert_nonempty stops the run when a constraint binds to zero objects (REF-02: three
# exceptions once matched nothing for a whole run). Defined inline because read_sdc
# leaves [info script] empty, so a path relative to this file cannot be resolved.
proc assert_nonempty {coll name} {
    set n [llength $coll]
    if {$n == 0} { error "SDC FAIL: '$name' matched 0 objects - constraint has no effect" }
    puts "SDC OK: '$name' matched $n objects"
}
assert_nonempty [get_ports rst] "false_path rst port"
assert_nonempty [all_inputs]    "all_inputs (driving cell)"
assert_nonempty [all_outputs]   "all_outputs (output delay + load)"

# Input drive: inv_2 on the data inputs; clk gets the same 0.15 ns edge as
# set_clock_transition (LIM-20). Output load 0.05 pF.
set_input_transition 0.0802 [all_inputs -no_clocks]
set_input_transition 0.15 [get_ports clk]
set_load 0.00955 [all_outputs]

# Signoff design-rule limits.
set_max_transition 0.75 [current_design]
set_max_fanout     16   [current_design]

# Full OCV as in OpenLane base.sdc: 5 percent early and late on clock and data paths, cell
# and net delays; CRPR on (docs/evidence/sdc_derate_n2_2026-09-29).
set_timing_derate -early 0.95
set_timing_derate -late  1.05
# A06 what-if additions: guard the vclk_host input port list; state the flow max capacitance (pF)
proc a06_nonempty {coll name} { set n [llength $coll]; if {$n == 0} { error "A06: $name binds to 0 objects" }; puts "A06 guard $name $n" }
a06_nonempty [get_ports {s_awaddr[*] s_awvalid s_wdata[*] s_wvalid s_bready s_araddr[*] s_arvalid s_rready}] "vclk_host input ports"
set_max_capacitance 0.2 [current_design]
