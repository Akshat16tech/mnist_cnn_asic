# Where the open-source flow stops

Each row is a limit of the open tools, the OpenLane flow or the sky130 PDK, what this design does instead,
and what a commercial signoff flow uses for the same step. The last column is general
practice, not something run on this design.

| Step | Limit here | What I did instead | Commercial signoff |
|---|---|---|---|
| SRAM timing | OpenRAM gives the macro a TT Liberty only | SS and FF estimate libraries scaled from TT (1.93 and 0.62); setup out of the SRAM fails only at 6.5530 x the TT clock-to-dout (sram_breakeven_waivers_s2b_2026-11-17) | Memory-compiler libraries characterized at every corner, often with LVF |
| On-chip variation | sky130 has no AOCV or POCV tables | Flat 5 % derate with CRPR; each 5 % costs 0.86 ns of setup at max_ss (derate_crpr_s2b_2026-11-18) | AOCV, POCV or LVF tables from the foundry in PrimeTime or Tempus |
| Crosstalk | OpenSTA has no delta-delay analysis | Coupling bracket: all coupling doubled takes setup to -0.7838 ns and hold to -0.1283 ns at max_ss (si_coupling_s2b_2026-11-19) | SI-aware STA (PrimeTime SI, Tempus SI) with timing windows |
| Extraction | OpenRCX with the PDK's rules | Checked against Magic extraction of the GDS: median ratio 1.0312 on the 200 largest nets (magic_vs_rcx_cap_s2b_2026-11-23) | StarRC or Quantus with foundry-qualified tech files |
| Timing ECO | OpenROAD ad808fd8 has repair_timing, used by steps 36 and 43 before detailed routing; the OpenLane 2.3.10 flow has no timing repair step after it | Scripted post-route ECO, replayed by one script, checked by LVS and equivalence (eco_chain_s2b_2026-11-17) | PrimeTime ECO or Tempus ECO, then ECO place and route in ICC2 or Innovus |
| Equivalence | EQY partitioning stalled on the flat netlist (63 GB written) | Flop-cut miter in Yosys and ABC, then case splits: 6,092 of 6,092 checks proven (equiv_casesplit2_1454_1462_s2b_2026-11-24) | Formality or Conformal |
| Dynamic IR | OpenROAD PSM is static only | Static IR 3.99 mV (1.99 VDD + 2.00 VSS, 210 core-edge sources; 3.52 mV with the earlier 224-source model), plus a lumped droop estimate of 6.85 to 52.62 mV per clock edge with grid resistance and 72.28 mV with no refill, over the 60 mV share (droop_s2b_2026-12-22) | Vectored and vectorless dynamic IR in RedHawk or Voltus |
| Physical verification | Open DRC decks, with the SRAM areas excluded from some rules | Two DRC engines, KLayout and Magic, on the same GDS, plus the check of the router on the routed database; the 79,522 items from sky130A.lydrc (back-end and off-grid rules) are all inside OpenRAM cells (drc_record_s2b_2026-11-20) | Calibre with the foundry's signoff deck |
| Metal fill | Not run on this block | Stated as a limit; maximum density checked, minimum not (density_s2b_2026-11-19) | Fill and density checks in the signoff PV tool |
| DFT | A gap in the flow: OpenLane 2.3.10 runs no scan or MBIST insertion step | Not in this version (DEC-14); a test-mode SDC sketch exists (test_mode_sdc_sketch_2026-11-20) | Scan insertion and ATPG, memory BIST, a test-mode signoff run |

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
