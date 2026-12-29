# Timing signoff

The block meets setup and hold at the 9 PDK corners at 15.5 ns, with no negative slack at any of them. The worst setup slack is +0.7534 ns at max_ss (100 C, 1.60 V, maximum RC) and the worst hold slack is +0.0643 ns at max_ff (-40 C, 1.95 V, maximum RC). The full table is in [RESULTS.md, Timing per corner](../RESULTS.md#timing-per-corner).

The layout is run p119_final_t1550_s2b. Its tag is signoff-15p5ns-s2b, on commit d2ce806. The older tag signoff-15.5ns-2026-10-30, on 1cc2665, names the same layout, with the same RTL and the same two SDC files, constraints_t1550.sdc and constraints_pnr_t1550.sdc ([RESULTS.md](../RESULTS.md#release-record)).

![Worst setup and hold slack at the 9 corners](../figures/08_timing/01_fig_corner_grid_s2b.png)

## Setup of the check

OpenSTA reads the final database, the SPEF of each RC corner and [constraints_t1550.sdc](../../syn/constraints_t1550.sdc). The clock is propagated, with 5 % derate each way, CRPR on, and an uncertainty of 0.5 ns for setup and 0.25 ns for hold. No clock source has been measured, so both uncertainties are assumed values ([CONSTRAINTS.md](../CONSTRAINTS.md)).

The SPEF comes from OpenRCX. Magic extracted the same GDS as a cross-check. On the 200 largest nets its median capacitance is 1.0312 times the OpenRCX value at nom, with single nets from 0.6663 to 1.1549. Over all 24,043 nets compared the median is 1.8918. Short nets set that number: Magic also counts metal inside the standard cells, which is inferred and was not split per net. The timing here uses the OpenRCX values ([magic_vs_rcx_cap_s2b_2026-11-23](../evidence/magic_vs_rcx_cap_s2b_2026-11-23)).

The PDK has one SRAM timing library, typical at 25 C and 1.80 V, and the flow used it at every corner. To cover the SRAM at the slow and fast corners, the 9 corners were run again with that library scaled for SS and FF. The worst setup and hold did not change ([sta_est_9corner_s2b_2026-10-30](../evidence/sta_est_9corner_s2b_2026-10-30)). The scaled libraries are estimates, so SRAM timing at SS and FF stays open as LIM-01 in [WAIVERS.md](../WAIVERS.md).

The 9 corners are three standard-cell libraries, each with three extractions. The SRAM library is the same at all of them.

| Corners | Liberty file, from the PDK of the record | sha256 (first 16) |
|---|---|---|
| ss_100C_1v60, with min, nom and max extraction | sky130_fd_sc_hd__ss_100C_1v60.lib | 9b24f0db3967ac67 |
| tt_025C_1v80, with min, nom and max extraction | sky130_fd_sc_hd__tt_025C_1v80.lib | 8e78e14442062dba |
| ff_n40C_1v95, with min, nom and max extraction | sky130_fd_sc_hd__ff_n40C_1v95.lib | fb61d91c55a7f85b |
| all 9, for the SRAMs | sky130_sram_1kbyte_1rw1r_8x1024_8_TT_1p8V_25C.lib | 7cd70c91074a336d |

The scaling factors are 1.93 for SS and 0.62 for FF. The tightest path out of an SRAM keeps +1.8718 ns at max_ss with them, and +1.0904 ns when the SS delays are doubled again. Hold into the SRAMs would reach zero if the macro needed +0.1054 ns of hold ([sram_breakeven_waivers_s2b_2026-11-17](../evidence/sram_breakeven_waivers_s2b_2026-11-17), [RESULTS.md](../RESULTS.md)).

Of the 0.5 ns setup uncertainty, 0.10 ns is jitter and 0.40 ns is margin ([clock_uncertainty_basis_2026-11-19](../evidence/clock_uncertainty_basis_2026-11-19)).

One library cell was compared with a circuit simulation: sky130_fd_sc_hd__dlygate4sd3_1, which is 2,779 of the 2,810 hold cells. At tt, 25 C and 1.80 V, the cell extracted with its parasitic capacitance has delays 0.7 to 8.6 % above Liberty, and output slews from 13.4 % below to 11.2 % above, 18 values each. The SPICE netlist of the PDK has no parasitics. Its delays are 16.9 to 31.6 % below Liberty and its slews 4.3 to 42.8 % below, which is why the extracted run is the comparison. The ss and ff corners were not simulated ([dlygate_spice_s2b_2026-12-28](../evidence/dlygate_spice_s2b_2026-12-28), [hold_cells_s2b_2026-11-18](../evidence/hold_cells_s2b_2026-11-18)).

## What sets the two worst paths

![Delay stage by stage along the worst setup path](../figures/08_timing/05_fig_worst_path_s2b.png)

![The worst setup path on the layout](../figures/08_timing/06_fig_path_map_s2b.png)

The worst setup path is the multiply in the shared requantizer, from `_29279_` to `_29726_`. Its data path takes 12.7467 ns: 8.3428 ns in 24 logic stages and 4.4039 ns, or 34.5 %, in buffers, of which the five-deep fanout tree on the first register takes 2.5105 ns. A two-cycle requantizer would split this path. That is an RTL change and waits for the next version ([DEC-21](../DECISIONS.md)).

The worst hold path has two gates between its registers. The capture clock arrives 0.2337 ns after the launch clock, which works against hold. Without the 0.25 ns hold uncertainty the slack would be 0.3144 ns. Both paths are taken apart line by line in [timing_paths_annotated_s2b_2026-11-20](../evidence/timing_paths_annotated_s2b_2026-11-20).

![Worst hold path at max_ff, arrival against required time](../figures/08_timing/17_fig_hold_path_s2b.png)

Setup at max_ss has 5 of 3,102 endpoints under 1 ns, all from `_29279_`. Hold at max_ff has 10 under 0.1 ns and 247 under 0.15 ns ([slack_endpoints_s2b_2026-12-29](../evidence/slack_endpoints_s2b_2026-12-29)).

![Worst slack at every endpoint by path group, setup at max_ss and hold at max_ff](../figures/08_timing/18_fig_endpoint_slack_s2b.png)

All 9 corners: [setup slack](../figures/08_timing/02_fig_slack_setup_s2b.png) and [hold slack](../figures/08_timing/03_fig_slack_hold_s2b.png) of the 3,102 endpoints.

Among the 1,000 setup paths in the report at max_ss, the median path has 15 cells between its start and its end, buffers included, and the worst path has 34. For the 1,000 hold paths at max_ff the median is 2 and the highest count is 6 ([signoff_checks_2026-12-28](../evidence/signoff_checks_2026-12-28), from max.rpt and min.rpt of step 11).

CRPR is worth 0.0762 ns at that hold corner. Without it the slack is -0.0119 ns, so the hold result depends on crediting the shared part of the clock tree. Setup at max_ss is +0.6442 ns with CRPR off ([derate_crpr_s2b_2026-11-18](../evidence/derate_crpr_s2b_2026-11-18)).

The derate has a break point too. On a straight line between 5 and 10 %, hold at max_ff reaches zero first, at 7.6 %, and setup at max_ss at 9.4 %. At 10 % they are -0.0593 and -0.1066 ns ([CONSTRAINTS.md](../CONSTRAINTS.md#sensitivity)).

![Worst hold slack at max_ff with one setting changed at a time](../figures/08_timing/15_fig_hold_effects_s2b.png)

## Why 15.5 ns

Three flow runs before any ECO gave the first picture at max_ss:

| Period | Setup slack at max_ss |
|---|---|
| 15.25 ns | +0.4476 ns |
| 15.5 ns | +0.9491 ns |
| 15.75 ns | +0.9050 ns |

The longer period came out with less slack than 15.5 ns, which showed that run-to-run spread is as large as the step between periods. Seven runs at or near 15.5 ns later put a number on it: +0.5531 to +0.9221 ns before the ECO, a range of 0.369 ns. The +0.9491 ns run in the table is p117_ring_c40h10_t1550, an earlier floorplan, not one of the seven p119 runs. 15.25 ns was rejected: its +0.4476 ns came from one run with no ECO and no signoff, and sits 0.079 ns above the 0.369 ns run-to-run range. 15.5 ns is not shown to be the fastest period the block can reach (DEC-20 in [DECISIONS.md](../DECISIONS.md), [flow_spread_s2b_2026-12-21](../evidence/flow_spread_s2b_2026-12-21)).

![Slack of flow runs with the period or the density varied](../figures/08_timing/08_fig_flow_spread_s2b.png)

Going from 19 to 15.5 ns raised power at max_ff and default activity from 37.35 mW on the last 19 ns run (p98) to 52.68 mW on s2b. Cell area is 292,722 um2 on p98 and 295,468 um2 on s2b ([qor.csv](../../analysis/qor/qor.csv)).

![Setup, hold, antenna nets, cell area and power of 14 runs from the 19 ns layout to s2b](../figures/08_timing/19_fig_qor_closure_s2b.png)

On the final layout, setup reaches zero at 14.7466 ns at max_ss, on the requantizer path. At the other 8 corners an input path sets the limit, through the 6.0 ns the SDC gives the host ([period_sweep_s2b_2026-11-19](../evidence/period_sweep_s2b_2026-11-19)). A host on another clock, 100 MHz for example, needs a synchronizer outside the block (DEC-18).

A host on the same clock tree needs less than those 6.0 ns. At SS the host model takes 0.7413 ns on the inputs and 0.2811 ns on the outputs ([io_budget_host_s2b_2026-11-17](../evidence/io_budget_host_s2b_2026-11-17)).

![Max delay outside the block: SDC of record against the host model](../figures/08_timing/16_fig_io_budget_s2b.png)

## What the ECO cost

The post-route ECO repaired the antennas and brought the worst SRAM address-pin slew to 0.0689 ns against a 0.077 ns target; 220 pins stay over the 0.04 ns vendor table at the SS corners (W-SLEW in [WAIVERS.md](../WAIVERS.md)). It took setup at max_ss from +0.8120 to +0.7534 ns, and hold fell at 8 of the 9 corners, most at max_ss, from +0.2803 to +0.1748 ns. At max_ff, the corner with the least hold margin, hold went from +0.0617 to +0.0643 ns. No slack turned negative. Antenna: 32 nets over the limit at the end of the flow, 47 after the first ECO route with the SRAM gates counted, 0 at the end ([IMPLEMENTATION.md](../IMPLEMENTATION.md), [eco_before_after_s2b_2026-12-23](../evidence/eco_before_after_s2b_2026-12-23)).

![Worst setup and hold slack before and after the post-route ECO, 9 corners](../figures/08_timing/14_fig_eco_slack_s2b.png)

The flow repaired hold to a margin of 0.15 ns at global routing. That margin was measured on estimated wires, and the signoff value of +0.0643 ns is measured on extracted ones. At 0.1 ns, hold had failed at ff after the antenna ECO, and 0.8 ns had added 6,477 hold buffers, so 0.15 ns was kept ([IMPLEMENTATION.md](../IMPLEMENTATION.md)).

## Reset

rst arrives asynchronously and is released through two flops, so the SDC makes it a false path. With that false path removed, removal at the two flops is -1.1424 to -3.1478 ns over the 9 corners and -3.6693 ns at -40 C and 1.60 V, a corner not claimed, which places the release against the clock edge and is the case the synchronizer is there for (W-RSTSYNC in [WAIVERS.md](../WAIVERS.md)). The first flop, `_29161_`, is the one that can go metastable. The released reset then meets setup and hold at all 10 corners checked, -40 C at 1.60 V included, with +1.0416 ns of setup and +0.2651 ns of hold at worst ([reset_timing_10corners_s2b_2026-12-25](../evidence/reset_timing_10corners_s2b_2026-12-25)).

![Clock and reset domains, with the host outside the block](../figures/08_timing/12_fig_domains.svg)

![Reset asserted and released against the clock, drawn from the RTL](../figures/08_timing/13_fig_reset_crossings.svg)

## Design rule checks at signoff

Max cap and max fanout have no violation at any of the 9 corners. Every max-slew violation is on an SRAM address pin, against the 0.04 ns where the vendor's timing table ends: 220 pins at each SS corner, the worst at 0.0689 ns, then 60, 45 and 27 at the max, nom and min TT corners, and 0 at FF ([RESULTS.md, Design rule violations per corner](../RESULTS.md#design-rule-violations-per-corner), W-SLEW in [WAIVERS.md](../WAIVERS.md)).

At max_ss, 2 of the 22 SRAM clock pins are over the 0.5 ns default of the SRAM library, the worst at 0.5164 ns. The other 8 corners were not measured (W-CLKSLEW, [clock_tree_s2b_2026-11-17](../evidence/clock_tree_s2b_2026-11-17)).

At every corner 44 endpoints are unconstrained. All of them are driven by tie cells, so no timing path ends there (LIM-14, [log_checks_s2b_2026-11-18](../evidence/log_checks_s2b_2026-11-18)).

The block's own timing library shows more hold slack at the inputs than the flat layout, so a parent chip should keep up to 0.4241 ns of extra input hold margin (W-BLOCKLIB, [block_lib_margin_s2b_2026-12-23](../evidence/block_lib_margin_s2b_2026-12-23)).

Against a host clock with the latency of this block, all outputs meet hold at the 9 corners, with +0.1698 ns at max_ff as the lowest slack. With 0.25 ns of hold uncertainty on that clock, output hold is below 0 at the 3 ff corners, -0.0802 ns at max_ff ([host_clock_outputs_s2b_2026-12-28](../evidence/host_clock_outputs_s2b_2026-12-28)).

| Corner | Output hold, ns | With 0.25 ns of hold uncertainty, ns |
|---|---|---|
| min_ff_n40C_1v95 | 0.1720 | -0.0780 |
| max_ss_100C_1v60 | 0.5338 | 0.2838 |
| nom_ff_n40C_1v95 | 0.1751 | -0.0749 |
| max_ff_n40C_1v95 | 0.1698 | -0.0802 |
| min_tt_025C_1v80 | 0.2648 | 0.0148 |
| nom_tt_025C_1v80 | 0.2673 | 0.0173 |
| max_tt_025C_1v80 | 0.2819 | 0.0319 |
| min_ss_100C_1v60 | 0.5296 | 0.2796 |
| nom_ss_100C_1v60 | 0.5169 | 0.2669 |

The table uses the 0.05 pF output load of the SDC. A lighter load makes the outputs switch earlier: at 0.00955 pF the slack at max_ff is +0.1356 ns, and -0.1144 ns with 0.25 ns of hold uncertainty ([host_output_load_s2b_2026-12-28](../evidence/host_output_load_s2b_2026-12-28)). The SDC gives the outputs a hold requirement of 0, so this margin belongs to the parent: it keeps the hold uncertainty of its clock plus the hold time of its flop at or below 0.1356 ns, or adds delay on the outputs. A next revision would put the requirement into the SDC and add the hold cells inside.

With 0.25 ns of hold uncertainty at 0.00955 pF, output hold is below 0 at the 3 ff corners (-0.1095 to -0.1144 ns, worst at max_ff) and the 3 tt corners (-0.0130 to -0.0300 ns), and above 0 at the 3 ss corners (+0.1908 to +0.2075 ns).

## Outside the claim

![Worst slack at 1.40 V, at -40 C and with coupling doubled](../figures/08_timing/11_fig_negatives_s2b.png)

Three conditions were measured and are not claimed.

At -40 C and 1.60 V, setup closes at 16.6 ns; at 15.5 ns it is -1.0869 ns. Hold there is -0.2849 ns with the host latency of the SDC, on an input path, and +0.8136 ns with the latency measured on the cold tree, so a parent chip has to give the block a clock that tracks it ([cold_host_model_s2b_2026-11-20](../evidence/cold_host_model_s2b_2026-11-20)). The period stays at 15.5 ns because 16.6 ns would slow the block in every condition to cover one corner outside the PDK's set of 9 (DEC-21, DEC-25).

The run at 16.6 ns has +0.0131 ns of setup. Its hold is the same -0.2849 ns, because a longer period does not move hold ([cold_16p6_s2b_2026-12-20](../evidence/cold_16p6_s2b_2026-12-20)).

OpenSTA has no crosstalk analysis, so all coupling capacitance was doubled at max_ss as a bound (W-XTALK, [si_coupling_s2b_2026-11-19](../evidence/si_coupling_s2b_2026-11-19)). The second column sets the host latency to the flop clock arrivals of that tree, 2.8635 to 3.9138 ns ([coupling_host_model_s2b_2026-12-29](../evidence/coupling_host_model_s2b_2026-12-29)).

| Worst slack, coupling x2, max_ss (ns) | Host latency of the SDC | Host clock of that tree |
|---|---|---|
| Setup | -0.7838 | -0.7838 |
| Hold | -0.1283 | +0.8080 |
| Input setup | +1.3569 | +0.7427 |
| Input hold | -0.1283 | +1.8197 |

The hold result depends on the host clock tracking the block's tree; the setup result does not.

The setup path is the requantizer multiply, register to register. It would close at about 16.3 ns, which is 15.5 + 0.7838. With coupling doubled, 16 of 3,102 endpoints are negative, all from `_29279_`. The worst path from any other startpoint has +1.1265 ns ([coupling_endpoints_s2b_2026-12-30](../evidence/coupling_endpoints_s2b_2026-12-30)). The negative hold path starts at the input s_araddr[0].

The paths into and out of the SRAMs stay positive in that run. At max_ss, setup is +6.2479 ns into them and +1.4575 ns out of them, and hold is +0.9466 and +8.4935 ns. At max_ff, hold into them is +0.2221 ns ([si_coupling_9corner_s2b_2026-12-19](../evidence/si_coupling_9corner_s2b_2026-12-19)). The SRAM delays in it are the typical library scaled to SS and FF, which are estimates (LIM-01, [si_coupling_s2b_2026-11-19](../evidence/si_coupling_s2b_2026-11-19)).

At 1.40 V, setup is -5.2999 ns at ss_100C_1v40 ([sta_supply_1v40_s2b_2026-12-23](../evidence/sta_supply_1v40_s2b_2026-12-23)).

## Next revision

Timing against coupling comes first, setup before hold. The cold corner comes second. [REDESIGN.md](../REDESIGN.md) has the order and what each step costs, and LIM-01 closes with an SRAM library characterized at SS and FF.
