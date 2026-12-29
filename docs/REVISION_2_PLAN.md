# Future implementation: revision 2

This page lists every item of the next revision of the block, why each one is needed, how it will be done and how it will be checked. Every number in a Today or Limit column is stated in the README, [RESULTS.md](RESULTS.md), [WAIVERS.md](WAIVERS.md), [REDESIGN.md](REDESIGN.md) or the record its row names. [REDESIGN.md](REDESIGN.md) keeps the item numbers that other pages cite, the order and what each item needs. The values and the checks are here.

## Ground rules for revision 2

1. The layout of record does not change. It stays p119_final_t1550_s2b at 15.5 ns, tag `signoff-15p5ns-s2b`. All revision 2 work runs on its own branch.
2. Every fix is reported as a pair of numbers: the value on the layout of record and the value after the fix, at the same corner, from the same kind of report.
3. A fix that makes another number worse is reported with that number too.
4. A revision 2 layout is called "trial, not signed off" until it has passed the same checks as the layout of record: 9-corner STA, the coupling bracket, DRC, LVS, antenna, IR and gate-level simulation.

## Group A: flow and layout changes, no RTL change

| # | Today | Change | Done when |
|---|---|---|---|
| A1 | Timing against coupling. All coupling doubled at max_ss: setup -0.7838 ns on the requantizer multiply; hold -0.1283 ns at the s_araddr inputs with the fixed host latency, +0.8080 ns with the host clock of that tree. With the clock nets as extracted and the rest doubled, hold is +0.2453 ns ([page 08](flow/08_timing.md), [si_coupling_s2b_2026-11-19](evidence/si_coupling_s2b_2026-11-19)) | Setup first: synthesis with the 15.5 ns target (A2) and a second pipeline stage in the requantizer, then rerun the same eight coupling runs. Hold at the inputs: state host-clock tracking as a parent requirement; add input hold buffers if the parent cannot meet it | Hold and setup at or above 0 with coupling doubled at max_ss, and the hold cell count reported against 2,810 |
| A2 | Synthesis had no clock-period target. WNS before placement is -22.6414 ns at nom_ss, ideal clocks and no wires, on the reset net with 1,460 loads. Placement, CTS and routing closed it. With SYNTH_ABC_BUFFERING it is -3.8782 ns ([synthesis_sta_s2b_2026-12-27](evidence/synthesis_sta_s2b_2026-12-27)). With reset held at 0, the endpoint _29723_ is at -6.4627 ns before placement, from _29439_ driving 305 pins, and at +1.1464 ns at signoff, both nom_ss ([prelayout_timing_s2b_2026-12-25](evidence/prelayout_timing_s2b_2026-12-25)) | Give ABC the 15.5 ns period, set SYNTH_ABC_BUFFERING, and buffer the high-fanout nets before placement | The ABC script has 15.5 ns in place of `{D}`. WNS before placement is better than -3.8782 ns at nom_ss. Cell count and area reported against 17,316 cells and 200,353 um2 |
| A3 | clk sits in the die corner and the root net is 2,006.6 um long. A 19 ns trial with clk above the root buffer cut the root net from 2,010.0 to 1,001.2 um. Mean flop arrival moved 0.0106 ns at most, and one max-cap violation appeared (D-074) | Put clk above the root buffer if the new floorplan leaves that slot free. No timing gain is expected | Root net under 1,100 um, 0 max-cap violations at 9 corners, max_ss WNS no worse than in the same run without the move |
| A4 | No metal fill; minimum density is not checked | Insert metal fill on a copy of the layout and run density and DRC | Density checks pass, DRC 0, and STA rerun with the fill to show its timing effect |
| A5 | 2,390 of the 2,810 hold cells protect paths that end between 0.25 and 0.5 ns of hold slack, which is the 0.25 ns hold uncertainty (REDESIGN.md item 9, [hold_attribution_s2b_2026-11-20](evidence/hold_attribution_s2b_2026-11-20)) | Hold repair on the corrected constraints: a new layout run with a hold uncertainty that has a stated source. It follows A1, which sets the hold margin to keep | Hold at or above 0 at every signoff corner, and the hold cell count reported against 2,810 |

## Group B: more corners and more margin, flow changes and analysis

| # | Today | Change | Done when |
|---|---|---|---|
| B1 | Cold corner (-40 C, 1.60 V), not claimed (DEC-21): setup -1.0869 ns on _29723_, closes at 16.6 ns with no layout change; hold -0.2849 ns with the host clock of the SDC, +0.8136 ns with one that tracks the block | Add the cold corner as a tenth signoff corner and close it | Setup and hold at or above 0 at the cold corner, at 15.5 ns or at the period it needs, stated either way |
| B2 | All 220 SRAM address pins are over the vendor's 0.04 ns table, worst 0.0689 ns at max_ss. 2 of 22 SRAM clock pins are over 0.5 ns, worst 0.5164 ns at max_ss. CTS ran with CTS_MAX_SLEW 0.5 (pnr/openlane/config.json:122). The 0.35 ns target for the clock pins is not met, and two CTS trials toward it were rejected ([clock_record_s2b_2026-11-20](evidence/clock_record_s2b_2026-11-20)) | Upsize or buffer the address nets. Place a clock buffer next to each SRAM clock pin (REDESIGN.md item 6). A clkbuf_16 there gives 0.0508 ns before wire | Address pins over 0.04 ns reported against 220, worst slew against 0.0689 ns. All 22 clock pins at or below 0.35 ns at every corner |
| B3 | Variation: a flat 5 % derate, because the PDK has no variation tables; at 10 % setup is -0.1066 ns at max_ss and hold -0.0593 ns at max_ff | Close timing with margin for a 10 % derate | Setup and hold at or above 0 with a 10 % derate |
| B4 | Supply droop: a lumped estimate with no refill from the grid gives up to 72.28 mV on a clock edge, over the 60 mV share | More decoupling near the SRAMs and a dynamic IR run in place of the estimate | Droop from a dynamic IR run, reported against 72.28 mV and the 60 mV share |
| B5 | Parent interface: the block's timing library overstates input hold by up to 0.4241 ns; output hold at max_ff is -0.1144 ns if the host clock carries 0.25 ns of hold uncertainty, +0.1356 ns without it | Regenerate the block library with the final clock latencies and add output hold margin | Library input hold error and output hold at max_ff reported against these values |

## Group C: RTL changes, full verification again

| # | Today | Change | Done when |
|---|---|---|---|
| C1 | The host has to keep the rules in [HOST_INTERFACE.md](HOST_INTERFACE.md). A start while busy hangs the run until reset. A start in the 4 clocks of ST_DONE is lost. After an image, a weight word sent before the next start stalls the bus until reset. Writes act on all 32 bits, and pixel writes are accepted during a run | Take start in ST_IDLE and in no other state. Clear the weight count at done and on an accepted start. Add WSTRB (4 input pins). Block pixel writes during a run | Each misuse case of HOST_INTERFACE.md has a directed test that passes, with a start in each clock of ST_DONE |
| C2 | 472 of the 2,753 flops are array entries the RTL never declares, 280 in the conv engine and 192 in fc2_buf. They take about 9,449 um2, 3.2 % of the standard-cell area ([IMPLEMENTATION.md](IMPLEMENTATION.md), [ledger_checks_s2b_2026-12-01c](evidence/ledger_checks_s2b_2026-12-01c)). The 4-bit index is the likely cause. They read X in gate-level simulation, and 500 of 500 digits are right | Size the index decode to the declared 9 and 10 entries (conv_engine.v:72-76, fsm_controller.v:107) | About 2,281 flops after synthesis. Cell area reported against 295,468 um2. The 10,000-image RTL run passes. The 16 SRAM read-data capture flops are the one group that still reads X |
| C3 | Power: no clock gating; the SRAMs draw 26.862 of 48.6888 mW at nom_tt whatever the chip select, 26.6529 mW of it at the clock pins ([lowpower_case_s2b_2026-11-22](evidence/lowpower_case_s2b_2026-11-22)). Of the 2,758 flops before mapping (2,753 in the final netlist), 2,607 have an enable ([enable_flops_s2b_2026-11-21](evidence/enable_flops_s2b_2026-11-21)). Synthesis built each one as a feedback path, so every flop is clocked on every cycle | Clock gating on the SRAM clock pins and the enable flops | Power with simulated activity reported against 41.159 mW, SRAM share against 26.862 mW. The 10,000-image RTL run passes |
| C4 | Reset: rst is a false path to the 2 synchroniser flops; with it removed the removal check fails at all 10 corners, -1.1424 to -3.1478 ns over the 9 PDK corners and -3.6693 ns at the cold corner; there is no MTBF figure | Time the reset release with a defined window and add an MTBF estimate for the synchroniser | Removal at or above 0, or an MTBF figure with its inputs stated |
| C5 | The testbench forces one flop, _29394_ (base_r[0]), to 0 during reset. The RTL resets it, but after mapping its D input depends on its own Q, so a power-up X stays. The SRAM read delay in the SDF is the typical 0.394 ns, not the 0.760 ns scaled to SS. Reset recovery and removal are not checked | Make reset the last gate at that D input and keep it through synthesis. Not tried yet. Add a reset check the simulator can run | 500 of 500 images at max_ss and min_ff without the testbench setting the flop, and with the reset check on; the SRAM delay stays typical until E2 closes |
| C6 | 121 address buffers come from a post-route ECO (REDESIGN.md item 8, [final_layout_p119_t1550_s2b_2026-10-30](evidence/final_layout_p119_t1550_s2b_2026-10-30)) | An address register per SRAM bank, placed next to its macros | The 0.077 ns slew target met as a placement result, without the ECO buffers |
| C7 | The two conv layers take 90.1 % of the clocks at 0.600 MAC per clock; the whole run does 0.579 MAC per clock on 5 MACs (DEC-23, REDESIGN.md item 10) | A conv dataflow that keeps weights in place | Clocks per image reported against 347,627, and MAC per clock against 0.579 |
| C8 | No DFT | Scan insertion with the RTL revision: scan on the 2,753 flops, a scan-enable tree, and memory BIST for the 11 SRAMs | Scan chains and memory BIST simulated, and test-mode timing reported at the signoff corners |

## Group D: model and data

| # | Today | Change | Done when |
|---|---|---|---|
| D1 | The training epoch was picked on the MNIST test set, which gives 99.03 % (LIM-25). On 50,000 QMNIST test images that neither training nor the epoch choice used, the same weights give 98.70 %; the cause of the difference is not separated | Hold out 5,000 training images to pick the epoch, then measure the test set once. The 66 biases are in logic, so new weights mean a new netlist and layout | Test accuracy measured once on images not used in training or selection; RTL equals the INT8 model on all 10,000 test images again |

## Group E: limits of the open-source tools

These stay stated limits in revision 2. E1 to E3 need a tool, a library or a macro this project does not have. E4 is scope.

| # | Limit | What would close it |
|---|---|---|
| E1 | No crosstalk analysis in OpenSTA; coupling is bounded by doubling the capacitance | A signoff tool with crosstalk analysis |
| E2 | SRAM timing at SS and FF: signoff uses the TT library at all corners; scaled by 1.93 and 0.62 it gives the same worst slacks, and setup out of the SRAM reaches zero at 6.5530 times the TT delay | Characterized SS and FF libraries of the SRAM macro |
| E3 | Inside the SRAMs: the full KLayout deck gives 79,522 items, as does the vendor GDS alone, and LVS does not look inside | A clean vendor macro, or a transistor-level check of the macro |
| E4 | Scope: one clock, one supply, no clock domain crossing, no pads, no tape-out | A chip-level project around this block |

## Process items

| # | Today | Change | Done when |
|---|---|---|---|
| P1 | The CI synthesis check first passed on GitHub on 2026-10-22 and has not run since the workflow changed on 2026-12-05 | Push to GitHub and let the workflow run | One green run on the current workflow, linked from the README |
| P2 | Rebuilds can differ: repeat runs of the power grid step wrote at least 10 different files unless the Python hash seed is fixed. None of the seeds tried (0 to 5, 12345) gives the step 20 DEF of the record, 09bc866b ([rebuild_compare_s2b_2026-11-28](evidence/rebuild_compare_s2b_2026-11-28)) | export PYTHONHASHSEED=0 in run_flow.sh, on the revision 2 branch | Two rebuilds with byte-equal netlist, ODB, DEF and SDC, including the power grid step |
| P3 | XOR, static IR, the AXI read hold assertion and OpenROAD's antenna check have no planted-fault run | One planted fault for each | Each check shown to fail on its planted fault |

## Order and time

Estimates for this laptop, one flow run at a time.

| Stage | Contents | Time |
|---|---|---|
| 1 | A1 to A4 on a branch, in one run, metal fill on a copy | 1 to 1.5 days |
| 2 | A1 to A4 run one at a time, to show what each one gains | 1.5 more days |
| 3 | C1 to C5 and D1: RTL changes and retraining, then unit tests, the 10,000-image RTL regression, equivalence and lint | 3 to 5 days |
| 4 | One flow build with A1 to A4 and group B on the new RTL, two or three closure runs, then signoff | 4 to 7 days |
| 5 | Gate-level simulation: 50 images per corner first, then 500 per corner (about 11 to 12 days per corner on this laptop; median 2,005.5 s per image, gls_sdf_500_s2b_2026-12-04) | 1 to 2 days, then 11 to 12 days per corner |

Stages 1 to 4 take 9.5 to 15 days. Stage 5 adds 1 to 2 days with 50 images per corner, or about 11 to 12 days per corner with 500. A5, C6, C7 and C8 are not in these estimates. The cold corner (B1) carries the most risk: closing it at 15.5 ns may need more runs, or a longer period.
