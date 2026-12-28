# Synthesis

Yosys 0.46 turned the RTL into 17,316 instances, among them 2,753 flops and the 11 SRAM macros, with 200,353.40 um2 of standard-cell area. The netlist, a0bf2e08, comes out byte for byte the same when the step is repeated, from the tagged RTL and from the RTL at the head of the branch ([synthesis_review_s2b_2026-11-18](../evidence/synthesis_review_s2b_2026-11-18), [resynth_line_shift_s2b_2026-12-16](../evidence/resynth_line_shift_s2b_2026-12-16)).

Apart from the SRAMs these are 17,305 standard cells: 7,759 AND-OR and OR-AND gates, 5,366 AND, OR, NAND and NOR gates, 2,753 flops, 706 multiplexers, 280 buffers, 200 XOR and XNOR gates, 197 inverters and 44 tie cells.

## Two versions of Yosys

The flow uses the Yosys that OpenLane 2.3.10 ships, 0.46, so the netlist can be rebuilt from the pinned container. The equivalence and formal checks use Yosys 0.65+57, installed separately and pinned on its own. Keeping the two apart lets the check tools move without touching the netlist of record ([TOOLS.md](../TOOLS.md)).

## How it was run

ABC mapped the logic with the DELAY 3 recipe and no clock-period target: the period placeholder in the recipe was not filled in. The timing was closed later, in placement, clock tree and routing. How far apart the two stages are shows in the first timing check after synthesis, at nom_ss with ideal clocks and no wires: -22.6414 ns, from the reset flop. With the reset held at 0 the worst path was still at -6.4627 ns, from one register driving 305 pins. Later repair removed both: signoff has no negative slack at the 9 corners, and the same endpoint has +1.1464 ns at nom_ss in signoff ([prelayout_timing_s2b_2026-12-25](../evidence/prelayout_timing_s2b_2026-12-25)). The next revision gives ABC the period ([REDESIGN.md](../REDESIGN.md)).

That reset path goes through net `_11016_`, which has one driver and 1,460 loads after synthesis ([synthesis_sta_s2b_2026-12-27](../evidence/synthesis_sta_s2b_2026-12-27)). In the final layout no net of the reset tree has more than 10 gate loads ([reset_timing_10corners_s2b_2026-12-25](../evidence/reset_timing_10corners_s2b_2026-12-25)).

Two settings of the synthesis step were tried later on the same RTL. Before placement, setup moves by +17.7474 ns with `SYNTH_SIZING` and by +18.7632 ns with `SYNTH_ABC_BUFFERING`, against the -22.6414 ns above. The first puts a stronger inverter on the reset net, which stays the worst path. With the second the reset is no longer the worst path. A full flow with either would replace the layout of record, so the setting is the candidate for the next revision ([synthesis_sta_s2b_2026-12-27](../evidence/synthesis_sta_s2b_2026-12-27)).

ABC also assumed 17.65 fF on each output it mapped, while the timing constraints put 50 fF on the block's outputs ([CONSTRAINTS.md](../CONSTRAINTS.md)).

The PDK's own value for that setting is 33.442 fF, the input of its inv_16. The configuration sets 17.65 in its place, and no reason for the choice is recorded.

## Where the area goes

![Standard-cell area by RTL module, synthesized with the hierarchy kept](../figures/02_synthesis/01_fig_area_blocks_s2b.png)

The figure comes from a separate run with the hierarchy kept, because the netlist of record is flat. It splits the logic by module and does not replace the totals here ([area_hier_s2b_2026-12-20](../evidence/area_hier_s2b_2026-12-20)).

The finished layout has 295,468.4 um2 of standard cells, against 200,353.40 um2 after synthesis. The difference is cells that later steps add:

| Class in the final layout | Cells | Area, um2 | Share |
|---|---|---|---|
| logic | 14,228 | 136,822.5 | 46.31 % |
| flops | 2,753 | 55,972.4 | 18.94 % |
| buffers and delay cells, without clock and hold | 3,806 | 38,847.3 | 13.15 % |
| taps | 22,782 | 28,504.8 | 9.65 % |
| hold cells | 2,810 | 28,080.7 | 9.50 % |
| clock buffers and clock loads | 410 | 5,536.6 | 1.87 % |
| antenna diodes | 615 | 1,539.0 | 0.52 % |
| tie cells | 44 | 165.2 | 0.06 % |

The flops take less area than after synthesis, 55,972.4 against 58,567.42 um2, because the resizer changed 2,344 of them to the smallest size, dfxtp_1 ([IMPLEMENTATION.md](../IMPLEMENTATION.md)). The table is from [area_split_s2b_2026-12-27](../evidence/area_split_s2b_2026-12-27), the numbers after synthesis from [synthesis_review_s2b_2026-11-18](../evidence/synthesis_review_s2b_2026-11-18).

Of the 2,753 flops, 472 hold array entries that the RTL never declares, 280 in the conv engine and 192 in fc2_buf. The routed netlist gives the INT8 digit on 500 of 500 images while these flops read X. The next revision sizes the arrays to the declared entries ([REDESIGN.md](../REDESIGN.md), [ledger_checks_s2b_2026-12-01c](../evidence/ledger_checks_s2b_2026-12-01c)).

Yosys also changed the encoding of the main state machine. The RTL has 10 states in four bits; the netlist has one flop per state, which the tool chose under its `auto` setting (06-yosys-synthesis/yosys-synthesis.log, lines 2202 to 2213, not in git). The default arm in the RTL covers the six unused four-bit codes, so it is not a recovery path of the netlist. The way back from a wrong state is rst. A defined return without it is an RTL change for the next revision.

## Comments changed after signoff

One RTL file, mac_array.v, had its comments edited after the layout was signed off. The synthesis was repeated on that RTL, and it gave the netlist of record again. A third run shows that this comparison can fail: one added comment line at the top of each file shifts the line numbers and gives another netlist, with 17,251 instances. So an equal netlist shows that the edit did not reach the logic, while a different cell count does not show that it did. Why the shift changes the result was not traced ([resynth_line_shift_s2b_2026-12-16](../evidence/resynth_line_shift_s2b_2026-12-16)).

That the netlist computes what the RTL says is a separate proof: 6,092 of 6,092 register-to-register checks ([equiv_casesplit2_1454_1462_s2b_2026-11-24](../evidence/equiv_casesplit2_1454_1462_s2b_2026-11-24)).

The PDK has two lists of cells to keep out, no_synth.cells for synthesis and drc_exclude.cells for the layout. The synthesis netlist has none of either. The layout of record has 7 `buf_16` from the second list, which the ECO added (W-DONTUSE in [WAIVERS.md](../WAIVERS.md)). scripts/checks/check_cell_exclusions.sh counts them, and the next ECO runs with the list as a tool setting.

## Left for the next revision

Of the 2,758 flops before mapping, 2,607 have an enable. The mapping built each enable as a feedback path around a plain flop, so these flops are clocked in every cycle and are the candidates for clock gating ([enable_flops_s2b_2026-11-21](../evidence/enable_flops_s2b_2026-11-21)).
