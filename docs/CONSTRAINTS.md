# Timing constraints

The layout of record, p119_final_t1550_s2b, uses two files: `syn/constraints_t1550.sdc` (signoff STA) and `syn/constraints_pnr_t1550.sdc` (placement, CTS, routing and resizer). They are identical except for two PnR-only limits (max transition and max fanout, under Design rules). Each is a copy of `syn/constraints.sdc` or `syn/constraints_pnr.sdc` with only the two create_clock periods changed to 15.5 ns. The comment lines inside the files were not edited with the period, so some still say 19 ns; the active lines are the ones below. The 19 ns layout p63_19ns_eco used `syn/constraints.sdc` and `syn/constraints_pnr.sdc` at 19 ns.

## Clock

| Line | Value | Reason | Evidence |
|---|---|---|---|
| create_clock clk | 15.5 ns | Period sweep on s2b from 15.5 to 13.5 ns: worst setup falls 1.0000 ns per ns of period at every corner and hold does not move. Worst setup reaches 0 at 14.7466 ns at max_ss (register to register); at the other corners the input group limits, between 11.04 and 14.61 ns | docs/evidence/period_sweep_s2b_2026-11-19, docs/RESULTS.md |
| create_clock vclk_host | 15.5 ns, no pin | The AXI host is clocked by its own copy of clk. Its source latency is the clock insertion measured on p90_19ns_ring_c40h10_ant: -early 0.9155 ns (earliest flop clock, min_ff) and -late 3.2996 ns (latest, max_ss), so the AXI input delays are launched from a clock that arrives like the core's | DEC-18; vclk_host_s2b_2026-11-17 re-measured 0.9259 / 3.3646 ns on s2b |
| set_clock_uncertainty -setup | 0.5 ns | After CTS the clock is propagated, so skew is real and the uncertainty covers only source jitter and unmodelled effects. No clock source is characterised (no PLL on chip; the clock comes from a pin), so 0.5 ns is an allowance, not a measurement | clock_uncertainty_basis_2026-11-19 |
| set_clock_uncertainty -hold | 0.25 ns | Same, for hold | clock_uncertainty_basis_2026-11-19 |
| set_clock_transition | 0.15 ns | Ideal-clock edge rate; ignored where the clock is propagated | The OpenROAD STA steps propagate clk, the one before CTS included (p119_final_t1550 step 30 log) |
| set_input_transition on clk | 0.15 ns | The clk pin is driven by a clock source, not a logic cell; the old inv_2 model gave 1.05 ns at the clock root | LIM-20 |

Known gap: the same 0.5 ns uncertainty is used before CTS, where it stands in for skew. The CTS-stage skew of 0.769 ns comes from a September run at 30 ns (LIM-21). On s2b the clock arrival spread over all sinks is 0.6866 ns at max_ss (clock_tree_s2b_2026-11-17). Placement-stage slack is not a signoff number.

## Inputs and outputs

| Line | Value | Reason | Evidence |
|---|---|---|---|
| set_input_delay -max on AXI inputs, against vclk_host | 6.0 ns | A cross-block budget for an AXI-Lite host on the same clock, kept from the 30 ns design. With vclk_host carrying the clock insertion, this gives the same input slacks at all 9 corners as adding the insertion to the delay on clk | DEC-03, DEC-18 |
| set_input_delay -min on AXI inputs, against vclk_host | 0.3 ns | Set as the earliest a synchronous host output can change after its clock edge. The host model gives 0.2337 ns at min_ff; the +0.5586 ns of input hold slack there covers the difference | DEC-03, DEBUG_JOURNAL D-013 |
| set_output_delay -max / -min | 6.0 / 0.0 ns | The same 6.0 ns budget for the host capturing outputs; 0.0 means no hold requirement at the host | DEC-03 for 6.0; no source for 0.0 |
| set_input_delay on rst, then set_false_path -from rst | 6.0 / 0.3 ns, false path | rst is asynchronous. Its assertion reaches only the 2 set pins of the 2-flop reset synchronizer; release is synchronized and timed (LIM-03). The input delay keeps rst from being reported as an unconstrained input; the false path removes the asynchronous arc | W-RSTSYNC, lim03_reset_deassert_s2b_2026-11-21 |
| set_driving_cell inv_2 on all inputs except clk | sky130_fd_sc_hd__inv_2 | A weak on-chip driver as a stand-in for the host's output; matches SYNTH_DRIVING_CELL | config_final_t1550.json |
| set_load on outputs | 0.05 pF (50 fF) | Output load for STA. Synthesis (ABC) assumes 17.65 fF; STA uses the heavier value, which is pessimistic for output setup and optimistic for output hold | resolved.json of p119_final_t1550_s2b (OUTPUT_CAP_LOAD) |

A written host model with its own I/O delays per corner, and a what-if run of these constraints with it at 9 corners, are in io_budget_host_s2b_2026-11-17 and sta_host_duty_s2b_2026-11-19: all 108 slacks positive. The SDC of record is unchanged.

## Design rules

| Line | Signoff | PnR | Reason | Evidence |
|---|---|---|---|---|
| set_max_transition | 0.75 ns | 0.6 ns | 0.75 ns is the flow default and half the standard-cell Liberty's max_transition of 1.5 ns. PnR uses 0.6 ns because two nets met the pre-route target and crossed 0.75 ns after detailed routing in run 9 (0.822 and 0.750 ns at ss) | docs/evidence/signoff_run9_2026-09-29 |
| set_max_fanout | 16 | 10 | Antenna diodes added after repair count as loads. A net with 12 logic loads plus 5 diodes reached 17 in run 9; PnR 10 leaves room for 6 | docs/evidence/signoff_run9_2026-09-29; LIM-20, LIM-22 |

The SRAM Liberty sets max_transition 0.04 ns on addr0, addr1 and wmask0 and its tables stop there, so SRAM address pins report slew violations: 220 at each ss corner, 60, 45 and 27 at max, nom and min tt, and 0 at the ff corners (sram_breakeven_waivers_s2b_2026-11-17). That is a characterisation limit of the vendor model, waived with the SRAM input-pin slack as the bound (docs/WAIVERS.md).

## On-chip variation

| Line | Value | Reason | Evidence |
|---|---|---|---|
| set_timing_derate -early | 0.95 | 5% OCV on clock and data paths, cell and net delays, the same form as OpenLane's base.sdc. The earlier form (-cell_delay -data) left clock-tree and wire variation unmodelled | docs/evidence/sdc_derate_n2_2026-09-29 |
| set_timing_derate -late | 1.05 | Same | Measured on run 8 at 9 corners: worst setup 1.134 to 0.970 ns, worst hold 0.657 to 0.562 ns, TNS 0 |

Clock reconvergence pessimism removal is on in OpenSTA (sta_crpr_enabled 1, mode same_pin), so the derate on the shared part of the launch and capture clock paths is removed. Equivalents: PrimeTime `timing_remove_clock_reconvergence_pessimism true`; Tempus CPPR enabled through its analysis mode.

A flat 5% derate is the simplest OCV model. PrimeTime and Tempus sign off with AOCV or POCV tables from the foundry; the sky130 PDK used here has none, so a flat derate is the available method.

## Guards

`proc assert_nonempty` and its three calls stop the SDC with an error if the rst port, the input list or the output list matches nothing, so a renamed port cannot silently remove a constraint.

## Not in the SDC, on purpose

- One clock domain, so no generated clocks, clock groups or CDC exceptions.
- No multicycle paths and no false paths other than rst.
- No source latency on clk itself; only vclk_host carries one, to model the host's clock.
- No case analysis or mode constraints: the design has one functional mode and no scan (DFT is not inserted).

## Which file to quote

`final/sdc/mnist_cnn_top.sdc` in the run folder is the SDC as the flow wrote it after PnR, so it carries the PnR limits: set_max_transition 0.6 and set_max_fanout 10 (lines 288 and 289 in p119_final_t1550_s2b). Signoff STA reads `syn/constraints_t1550.sdc` (SIGNOFF_SDC_FILE), which keeps 0.75 ns and 16. Limits are quoted from the signoff file, not from final/sdc.

The comments at the top of both t1550 SDCs still describe the 19 ns layout: the clock comment says 19 ns and line 8 says the constraints were signed off on p63_19ns_eco. Only the two create_clock periods were changed to 15.5 ns. The SDCs of record are frozen, so the comments stay as they are; this file and the create_clock lines give the values that apply. The reasons for the rst false path and the uncertainty values are in the Inputs and outputs and Clock tables above.

## History

- REF-02 in docs/DECISIONS.md: the first SDC carried three exceptions that matched no object for a whole run. They were removed, and `assert_nonempty` was added so that cannot happen silently again.
- DEC-03: the single 2.0 ns input delay was split into -max 6.0 and -min 0.3; the effect on hold is in DEC-03 and DEBUG_JOURNAL D-013.
- DEC-01: the period moved from 30 ns to 19 ns on 2026-10-08.
- docs/history/SDC_HISTORY.md holds the full text of both files as they stood before their comments were shortened on 2026-10-08, with sha256 before and after. Only comments changed then.
- The AXI slave fix after signoff (DEC-13) added no top-level port, so these files did not change with it.
- On 2026-10-22 a commit added the measured clock insertion to the AXI input delays in both SDC files: -max 6.0 to 9.459 ns, -min 0.3 to 1.254 ns (D-071). The signed-off p63_19ns_eco used 6.0 / 0.3.
- The 15.5 ns files (constraints_t1550.sdc, constraints_pnr_t1550.sdc) are copies of the 19 ns files with only the two create_clock periods changed; they are the SDC of record for p119_final_t1550_s2b.
- The vclk_host form replaced the 9.459 / 1.254 ns input delays on clk with 6.0 / 0.3 ns against a virtual host clock carrying the insertion as source latency, with the same slacks at all 9 corners (DEC-03 for the split delays, DEC-18 for the host clock). The comment at syn/constraints_t1550.sdc:20 cites D-077, which is the global-route hold margin; the SDC is frozen, so the comment stays.
