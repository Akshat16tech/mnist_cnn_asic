# SRAM timing at SS and FF with scaled estimate libraries (2026-10-06)

The SRAM macro ships one Liberty file (TT, 1.8 V, 25 C), and a transistor-level characterization did not fit on this laptop (docs/evidence/sram_trim_read_2026-10-05).
This folder times the signed-off database at all 9 corners with SS and FF copies of that file. They are ESTIMATES, not characterized libraries.

## Method

- Ratios: scale/lib2.py interpolates sky130_fd_sc_hd inv_1, nand2_1, buf_4 and dfxtp_1 rise and fall delays at one common slew and load in the ss_100C_1v60, tt_025C_1v80 and ff_n40C_1v95 libraries (scale/lib2_rerun.txt, identical to the 2026-09-30 run). Over 8 arcs ss/tt is 1.32 to 1.93 and ff/tt 0.62 to 0.82 (scale/factors.txt).
- SS library: every cell_rise, cell_fall, rise/fall_transition and rise/fall_constraint value of the TT file times 1.93 (the largest ratio, pessimistic for setup). FF library: times 0.62 (the smallest ratio, pessimistic for hold). scale/scale.py checks the value count, the scaling error and that the text outside the timing tables is unchanged; the library name was then corrected (scale/rename_*.diff, 1 line each).
- Not scaled: index axes, capacitances, power, max_transition, the operating_conditions block and voltage_map (TT values); only nom_voltage and nom_temperature were changed.
- The hold constraint (-0.056 ns in TT) becomes -0.035 ns in the FF copy, a tighter requirement; in the SS copy it becomes -0.108 ns, which is optimistic, so hold is judged at the FF corners.
- STA: OpenROAD with the read lines of the per-corner scripts in docs/evidence/clock_period_eco2_2026-09-30 (SRAM Liberty swapped), propagated clock, then tcl/body.tcl. SS corners use the SS copy, FF corners the FF copy, TT corners the vendor file. The max_ss run also repeats the 2026-09-30 SRAM delay sweep (scale/sweep_body.tcl).
- Controls: ctl_max_ss_TT and ctl_max_ff_TT use the vendor TT file and reproduce the standalone signoff STA (setup 1.446459 ns max_ss, hold 0.089349 ns max_ff); 15 of 18 overall setup and hold values equal docs/evidence/signoff_checks_eco2_2026-09-30/packB/sta_table.txt to 4 decimals; the others differ because the SRAM library changed: max_ff_n40C_1v95 setup_all, min_ff_n40C_1v95 setup_all, nom_ff_n40C_1v95 setup_all.

## Result

- worst over the 9 corners: setup from the SRAM +6.060 ns (max_ss_100C_1v60), setup into the SRAM +16.206 ns (max_ss_100C_1v60), hold from the SRAM +14.870 ns (nom_ff_n40C_1v95), hold into the SRAM +0.165 ns (min_ff_n40C_1v95). Negative slacks: 0 of 54 corner values.
- Setup from the SRAM at max_ss: 6.060276 ns with the SS estimate against 6.472654 ns with TT. The sweep crosses zero at 8.5331 x the SS estimate, which is 16.47 x the TT delay (the TT-only sweep gave 16.48 x).
- Hold into the SRAM at max_ff: 0.170215 ns with the FF estimate against 0.191495 ns with TT.
- The block-level worst setup and hold do not change at SS (max_ss 1.446459 / 0.489085 ns) and worst hold does not change at FF (max_ff 0.089349 ns). At TT and FF corners the worst setup path starts at an SRAM; the FF estimate makes it faster (max_ff setup +0.168 ns against TT), the optimistic direction for setup, which does not matter at those corners (over 11 ns of slack).
- Max-slew violators: 220 at SS and TT corners and 199/202/206 at FF (min/nom/max), the same with the vendor TT file, so they do not come from the estimates. Classified in slew_violators.csv:

  max_ss_100C_1v60: count 220, parsed 220 (all), on SRAM pins 220, srams 11; by port: sram:addr0=110 sram:addr1=110; worst slew 0.34 ns
  max_ff_n40C_1v95: count 206, parsed 206 (all), on SRAM pins 206, srams 11; by port: sram:addr0=108 sram:addr1=98; worst slew 0.16 ns

## Limits

- The SRAM numbers are estimates: a std-cell ratio says nothing about the bitline, sense amplifier or the replica timing inside the macro. The 8.53 x margin on top of the SS estimate is what makes the setup conclusion reliable, not the estimate itself.
- The signoff database and its reported slacks still use the TT SRAM file at every corner.

## Table (slack in ns)

| run | SRAM lib | setup all | hold all | setup from SRAM | setup into SRAM | hold from SRAM | hold into SRAM | max slew viol |
|---|---|---|---|---|---|---|---|---|
| min_ss_100C_1v60 | SS x1.93 | 2.486516 | 0.624180 | 6.254458 | 16.625046 | 15.114042 | 1.070546 | 220 |
| min_tt_025C_1v80 | TT x1.0 | 10.203401 | 0.241141 | 10.203401 | 22.825727 | 14.931070 | 0.404405 | 220 |
| min_ff_n40C_1v95 | FF x0.62 | 11.713848 | 0.120390 | 11.713848 | 25.183859 | 14.875812 | 0.164839 | 199 |
| nom_ss_100C_1v60 | SS x1.93 | 1.982500 | 0.565018 | 6.157439 | 16.400480 | 15.087146 | 1.083142 | 220 |
| nom_tt_025C_1v80 | TT x1.0 | 10.134274 | 0.204239 | 10.134274 | 22.702229 | 14.916413 | 0.411144 | 220 |
| nom_ff_n40C_1v95 | FF x0.62 | 11.652281 | 0.125427 | 11.652281 | 25.106527 | 14.870131 | 0.166569 | 202 |
| max_ss_100C_1v60 | SS x1.93 | 1.446459 | 0.489085 | 6.060276 | 16.206367 | 15.067450 | 1.100333 | 220 |
| max_tt_025C_1v80 | TT x1.0 | 10.053448 | 0.153591 | 10.053448 | 22.586609 | 14.906373 | 0.419006 | 220 |
| max_ff_n40C_1v95 | FF x0.62 | 11.577054 | 0.089349 | 11.577054 | 25.031719 | 14.871571 | 0.170215 | 206 |
| ctl_max_ss_TT | TT x1.0 | 1.446459 | 0.489085 | 6.472654 | 16.302156 | 14.728579 | 1.048253 | 220 |
| ctl_max_ff_TT | TT x1.0 | 11.408704 | 0.089349 | 11.408704 | 24.992579 | 15.010276 | 0.191495 | 206 |

Files: lib/ (the two estimate libraries), scale/ (scale.py, lib2.py, lib2_rerun.txt, factors.txt, sweep_body.tcl, rename diffs, checksums before the rename), tcl/ and log/ (11 corner runs, 2 max-slew runs), slack_table.csv, slew_violators.csv, slew_summary.txt. MANIFEST.sha256 covers every file.
