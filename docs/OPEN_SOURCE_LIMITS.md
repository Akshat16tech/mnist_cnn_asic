# Where the open-source flow stops

Each row is a limit of the open tools, the OpenLane flow or the sky130 PDK, what this design does instead,
and what a commercial signoff flow uses for the same step. The last column is general
practice, not something run on this design.

| Step | Limit here | What I did instead | Commercial signoff |
|---|---|---|---|
| SRAM timing | OpenRAM gives the macro a TT Liberty only | SS and FF estimate libraries scaled from TT (1.93 and 0.62); setup out of the SRAM reaches zero at 6.5530 x the TT clock-to-dout (sram_breakeven_waivers_s2b_2026-11-17) | Memory-compiler libraries characterized at every corner, often with LVF |
| On-chip variation | sky130 has no AOCV or POCV tables | Flat 5 % derate with CRPR; each 5 % costs 0.86 ns of setup at max_ss (derate_crpr_s2b_2026-11-18) | AOCV, POCV or LVF tables from the foundry in PrimeTime or Tempus |
| Crosstalk | OpenSTA has no delta-delay analysis with timing windows; read_spef scales all coupling capacitance by one factor (si_band_s2b_2026-12-20/README.md:3) | Coupling bracket: all coupling doubled takes setup to -0.7838 ns and hold to -0.1283 ns at max_ss (si_coupling_s2b_2026-11-19) | SI-aware STA (PrimeTime SI, Tempus SI) with timing windows |
| Extraction | OpenRCX with the PDK's rules | Checked against Magic extraction of the GDS: median ratio 1.0312 on the 200 largest nets (magic_vs_rcx_cap_s2b_2026-11-23) | StarRC or Quantus with foundry-qualified tech files |
| Timing ECO | OpenROAD ad808fd8 has repair_timing, used by steps 36 and 43 before detailed routing; the OpenLane 2.3.10 flow has no timing repair step after it | Scripted post-route ECO, replayed by one script, checked by LVS and equivalence (eco_chain_s2b_2026-11-17) | PrimeTime ECO or Tempus ECO, then ECO place and route in ICC2 or Innovus |
| Equivalence | EQY partitioning stalled on the flat netlist (63 GB written) | Flop-cut miter in Yosys and ABC, then case splits: 6,092 of 6,092 checks proven (equiv_casesplit2_1454_1462_s2b_2026-11-24) | Formality or Conformal |
| Dynamic IR | OpenROAD PSM is static only | Static IR 3.99 mV (1.99 VDD + 2.00 VSS, 210 met5 sources, 200 at the strap ends on the two edges and 10 further in; 3.52 mV with the earlier 224-source model, 1.79 mV VDD + 1.73 mV VSS), plus a lumped droop estimate of 6.85 to 52.62 mV per clock edge with grid resistance and 72.28 mV with no refill, over the 60 mV share (droop_s2b_2026-12-22) | Vectored and vectorless dynamic IR in RedHawk or Voltus |
| Physical verification | Open DRC decks, with the SRAM areas excluded from some rules | Two DRC engines, KLayout and Magic, on the same GDS, plus the check of the router on the routed database; the 79,522 items from sky130A.lydrc (back-end and off-grid rules) are all inside OpenRAM cells (drc_record_s2b_2026-11-20) | Calibre with the foundry's signoff deck |
| Metal fill | Not run on this block | Stated as a limit; maximum density checked, minimum not (density_s2b_2026-11-19) | Fill and density checks in the signoff PV tool |
| DFT | A gap in the flow: OpenLane 2.3.10 runs no scan or MBIST insertion step | Not in this version (DEC-14); a test-mode SDC sketch exists (test_mode_sdc_sketch_2026-11-20) | Scan insertion and ATPG, memory BIST, a test-mode signoff run |

## The six limits that bound a claim

1. SRAM timing at SS and FF. With the estimate libraries setup and hold are met on every SRAM path: the lowest setup from dout is +1.8718 ns at max_ss, and it reaches zero at 6.5530 x the TT clock-to-dout (LIM-01, sram_breakeven_waivers_s2b_2026-11-17). The PDK gives the macro a TT library, so the SS and FF libraries are that one scaled by 1.93 and 0.62. Scaling was chosen after ngspice runs of one read, on the full and on a trimmed netlist, went over the 1 h and 2 GB set for them (sram_trim_read_2026-10-05). A characterized library at each corner and one more signoff STA would close it.
2. Inside the SRAM macros. Outside them LVS matches and the KLayout flow deck gives 0. Inside, sky130A.lydrc gives 79,522 items, and the vendor GDS alone gives the same rules and counts (W-DRC-SRAM); LVS compares the 11 macros by pins, so an open or a short inside one would not show (W-LVS-SRAM). The vendor macro is used as delivered. A macro released with a foundry deck result and a transistor-level netlist would close it.
3. Crosstalk. Timing closes at the 9 corners without it. The coupling bracket, its hold and setup numbers and the repair are item 1 of docs/REDESIGN.md. A commercial SI run adds timing windows, which show the neighbours that switch together.
4. Dynamic IR. Static drop is 1.989 mV on VDD and 2.001 mV on VSS, 3.99 mV of a 30 mV budget, and the worst EM is 26.9 % of the tech LEF limit (W-IR). The drop on a clock edge is estimated: 6.85 to 52.62 mV with grid resistance and 72.28 mV with no refill, over the 60 mV share (droop_s2b_2026-12-22). OpenROAD PSM is static, so the estimate is stated and not a simulated value. A vectored dynamic IR run with a package model would replace it.
5. SRAM read delay in gate-level simulation. At max_ss 500 of 500 images match with SRAM setup and hold checks. The read delay there is the typical 0.394 ns, as the flow writes it, and the value scaled to SS is 0.760 ns; on image 0 the digit still matches at 3.55 ns and fails at 4.73 ns (gls_sdf_500_max_ss_s2b_2026-12). An SDF from a characterized SS library and a rerun of the 500 images would close it.
6. Reset recovery and removal. The release from the second synchroniser flop meets setup and hold at 10 corners, with +1.0416 and +0.2651 ns at the worst (reset_timing_10corners_s2b_2026-12-25). The rst port is asynchronous by design and a false path in the SDC; with that path timed, removal is -1.1424 ns at min_ff to -3.1478 ns at max_ss over the 9 corners and -3.6693 ns at -40 C and 1.60 V, a corner not claimed, and the synchroniser is there to take that release (W-RSTSYNC). The simulator reads negative recovery limits as positive, so its 4 reports at min_ff are check artifacts (W-GLS-RST). A metastability figure for the flop and a simulator that takes negative limits would close it.

## Flow stages and their commercial counterparts

| Stage | Here | Commercial |
|---|---|---|
| Synthesis | Yosys and ABC | Design Compiler or Genus |
| Floorplan, place, CTS, route | OpenROAD inside OpenLane 2 | ICC2 or Innovus |
| Parasitic extraction | OpenRCX | StarRC or Quantus |
| Static timing | OpenSTA | PrimeTime or Tempus |
| Power and IR | OpenROAD PSM, OpenSTA power | PrimePower, RedHawk or Voltus |
| DRC, LVS | KLayout, Magic, Netgen | Calibre |
| Equivalence | Yosys and ABC miter | Formality or Conformal |
| Gate-level simulation | OSS-CVC, Icarus | VCS or Xcelium |

## Coupled nets behind the crosstalk row

Coupling capacitance of 12 nets picked by hand, from the max SPEF (coupled_nets_s2b_2026-12-24/result.tsv). Which neighbours switch together is not known here.

| Net | Total, pF | Coupled share | Two largest neighbours, pF |
|---|---|---|---|
| net3101 | 0.1225 | 87.1 % | net3109 0.0480, net3105 0.0471 |
| net5704 | 0.2466 | 80.3 % | net5701 0.0778, net5702 0.0390 |
| net5731 | 0.2476 | 79.3 % | net5734 0.0473, net5729 0.0378 |
| net1182 | 0.2224 | 78.2 % | net5705 0.0806, net1187 0.0380 |
| net5703 | 0.1896 | 70.6 % | net5702 0.0672, net1182 0.0246 |
| net5732 | 0.2318 | 69.8 % | net5734 0.0859, net885 0.0441 |
| net1187 | 0.2275 | 66.8 % | net880 0.0389, net5701 0.0385 |
| net5728 | 0.1970 | 64.7 % | net5735 0.0376, net5729 0.0375 |
| clknet_4_15_0_clk | 0.0360 | 62.2 % | ld_word[6] 0.0104, net1106 0.0060 |
| clknet_3_7_0_clk | 0.0782 | 61.6 % | net3092 0.0186, ld_word[6] 0.0120 |
| net5730 | 0.2134 | 61.6 % | net5735 0.0449, net5734 0.0391 |
| clknet_5_21__leaf_clk | 0.2120 | 35.0 % | net849 0.0252, net816 0.0235 |

In the eight coupling runs at max_ss and max_ff the SRAM paths keep positive slack. The lowest setup is +1.3458 ns out of an SRAM at max_ss with data coupling doubled, and the lowest hold is +0.0866 ns into one at max_ff with data coupling removed (si_coupling_s2b_2026-11-19, sid_ logs).

| Log | Setup into an SRAM, ns | Hold into an SRAM, ns | Setup out of an SRAM, ns | Hold out of an SRAM, ns |
|---|---|---|---|---|
| si_max_ff_n40C_1v95_0.0.log | +12.5788 | +0.0928 | +5.5970 | +7.8785 |
| si_max_ff_n40C_1v95_2.0.log | +11.7521 | +0.2221 | +5.1973 | +7.9156 |
| si_max_ss_100C_1v60_0.0.log | +8.0192 | +0.7527 | +2.2679 | +8.4863 |
| si_max_ss_100C_1v60_2.0.log | +6.2479 | +0.9466 | +1.4575 | +8.4935 |
| sid_max_ff_n40C_1v95_0.0.log | +12.5250 | +0.0866 | +5.6165 | +7.8278 |
| sid_max_ff_n40C_1v95_2.0.log | +11.7904 | +0.1986 | +5.1821 | +7.9609 |
| sid_max_ss_100C_1v60_0.0.log | +7.8755 | +0.7481 | +2.3632 | +8.3122 |
| sid_max_ss_100C_1v60_2.0.log | +6.3553 | +1.0217 | +1.3458 | +8.6676 |

The number at the end of a log name is the factor on the coupling, 0 or 2. The si_ logs scale all of it; the sid_ logs leave the coupling on the clock nets as extracted.
