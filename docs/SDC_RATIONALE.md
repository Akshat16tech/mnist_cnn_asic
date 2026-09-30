# SDC rationale

Two files, one design: `syn/constraints.sdc` (signoff STA) and `syn/constraints_pnr.sdc` (placement, CTS, routing and resizer). They are identical except for two PnR-only limits (max transition and max fanout, under Design rules). Every active line is below with the reason it exists and the measured number behind it. The same SDC is read unchanged by PrimeTime or Tempus; Innovus and ICC2 would load it per analysis view instead of through OpenLane's corner list.

## Clock

| Line | Value | Reason | Evidence |
|---|---|---|---|
| create_clock clk | 30.0 ns | Measured minimum period on so_ef854d9_eco2, half-cycle aware: 28.55 ns at max_ss, 14.45 to 15.08 ns at tt, 9.18 to 9.58 ns at ff. 30 ns keeps the slow corner closed with margin; the SRAM has no slow Liberty, so the margin also covers that unknown, bounded in LIM-01 | DECISIONS.md DEC-01; eco2 worst setup +1.446 ns at max_ss |
| set_clock_uncertainty -setup | 0.5 ns | After CTS the clock is propagated, so skew is real and the uncertainty covers only source jitter and unmodelled effects. No clock source is characterised (no PLL on chip; the clock comes from a pin), so 0.5 ns is an allowance, not a measurement | This file |
| set_clock_uncertainty -hold | 0.25 ns | Same, for hold | This file |
| set_clock_transition | 0.15 ns | Ideal-clock edge rate before CTS; ignored once the clock is propagated | OpenROAD propagates after CTS (cts.tcl, rcx.tcl) |
| set_input_transition on clk | 0.15 ns | The clk pin is driven by a clock source, not a logic cell; the old inv_2 model gave 1.05 ns at the clock root | LIM-20 |

Known gap: before CTS the same 0.5 ns uncertainty stands in for skew, but the measured skew at CTS-stage STA is 0.769 ns (LIM-21). Pre-CTS optimization therefore sees about 0.27 ns less pessimism than reality. This only affects the placement-stage slack, which is not a signoff number.

## Inputs and outputs

| Line | Value | Reason | Evidence |
|---|---|---|---|
| set_input_delay -max on AXI inputs | 6.0 ns | 20% of the period for an assumed AXI-Lite host clocked by the same clock (matches IO_DELAY_CONSTRAINT 20) | config.json |
| set_input_delay -min on AXI inputs | 0.3 ns | The host holds data 0.3 ns after its clock edge. With about 2.57 ns of clock insertion delay inside the chip (measured in so_6cb33c4), this needs hold cells on input paths; the design has 44 | so_6cb33c4 hold on 27 input ports; run 8 netlist |
| set_output_delay -max / -min | 6.0 / 0.0 ns | Same 20% budget for the host capturing outputs; 0.0 means no hold requirement at the host | This file |
| set_input_delay on rst, then set_false_path -from rst | 6.0 / 0.3 ns, false path | rst is asynchronous. Its assertion reaches only the 2 set pins of the 2-flop reset synchronizer; release is synchronized. The input delay keeps rst from being reported as an unconstrained input; the false path removes the untimeable asynchronous arc | docs/evidence/reset_sync_n1_2026-09-29 |
| set_driving_cell inv_2 on all inputs except clk | sky130_fd_sc_hd__inv_2 | A weak on-chip driver as a stand-in for the host's output; matches SYNTH_DRIVING_CELL | config.json |
| set_load on outputs | 0.05 pF (50 fF) | Output load for STA. Synthesis (ABC) assumes 17.65 fF; STA uses the heavier value, so it is the pessimistic side | config.json comment on OUTPUT_CAP_LOAD |

## Design rules

| Line | Signoff | PnR | Reason | Evidence |
|---|---|---|---|---|
| set_max_transition | 0.75 ns | 0.6 ns | 0.75 ns is the flow default and half the standard-cell Liberty's max_transition of 1.5 ns. PnR uses 0.6 ns because two nets met the pre-route target and crossed 0.75 ns after detailed routing in run 9 (0.822 and 0.750 ns at ss) | docs/evidence/signoff_run9_2026-09-29 |
| set_max_fanout | 16 | 10 | Antenna diodes added after repair count as loads. A net with 12 logic loads plus 5 diodes reached 17 in run 9; PnR 10 leaves room for 6 | docs/evidence/signoff_run9_2026-09-29; LIM-20, LIM-22 |

The SRAM Liberty sets max_transition 0.04 ns on addr0, addr1 and wmask0 and its tables stop there, so every SRAM address pin reports a slew violation. That is a characterisation limit of the vendor model, waived with the SRAM input-pin slack as the bound (docs/WAIVERS.md).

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
- No explicit clock source latency; the clock is taken as ideal at the pin.
- No case analysis or mode constraints: the design has one functional mode and no scan (DFT is not inserted).
