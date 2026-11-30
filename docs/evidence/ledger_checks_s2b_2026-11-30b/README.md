# Ledger checks on the s2b record, 30 Nov, second set

Layout of record p119_final_t1550_s2b at 15.5 ns, repository at f49b409. ledger_b18.txt to ledger_b29.txt are read-only checks on the run folders, the committed evidence and the RTL. sta28/ holds a standalone OpenSTA run on the final netlist and max SPEF at three clock duty cycles. The rows for D3, E8, E11 and P17 come from ledger_b2.txt in ledger_checks_s2b_2026-11-30, which checked them but had no row for them.

IDs are from the issue list. K-12 is written with a hyphen, as K-11 was on 30 Nov; line 114 of ledger_b19.txt carries the same change and is otherwise the file as written. RECORDED means the named file shows the result in the row; OPEN means it does not.

| ID | Status | File | Result |
|---|---|---|---|
| X5 | RECORDED | ledger_b18.txt | RCX_RULESETS in resolved.json: nom_* rules.openrcx.sky130A.nom.calibre (size 45409, hash 0b0678968a3d8665 as printed), min_* rules.openrcx.sky130A.min.calibre (45435, b11177d33b33878c), max_* rules.openrcx.sky130A.max.calibre (45404, 008ce6e4867fa9a6), all under volare 0fe599b2. The min, nom and max SPEF headers name OpenROAD ad808fd83c0766ab5e0401381d56d485e92b2845, 29 Oct 2026. The 30 Nov listing cut this line, so X5 was OPEN there |
| E7 | RECORDED | ledger_b18.txt, ledger_b20.txt, ledger_b26.txt, ledger_b27.txt | Parent run p119_final_t1550: "Yosys 0.46" (git e97731b9) appears 5 times, in 05-yosys-jsonheader and 06-yosys-synthesis; "Yosys 0.65+57" (git 9d0cdb855) appears 4 times, only in tmp/, in the .bb.v files written at 19:36 on 28 Oct (ledger_b27 lines 83 to 96; the header shown declares module sky130_sram_1kbyte_1rw1r_8x1024_8, the SRAM black-box stub). "Magic 8.3" appears 4 times in each run. The s2b listing has no Yosys line |
| F2 | RECORDED | ledger_b19.txt | Folders equivalence_s2b_2026-10-29, equiv_casesplit2_1452_s2b_2026-11-24 and equiv_casesplit2_1454_1462_s2b_2026-11-24. Synthesis netlist against final netlist: Yosys miter cut at the flops, ABC iprove UNSATISFIABLE, with a canary that changes instance _22712_ (README line 7). RTL against synthesis: 6,074 of 6,092 after the 55 undecided checks ran one at a time at 600 s, 37 UNSAT, 18 timed out, 0 SAT (README line 15); check 1452 by a two-register case split, 4 of 4 sub-cases UNSAT in 1,261 to 1,457 s; checks 1454 to 1462 by the same split, after which that README states all 6,092 are proven |
| F3 | RECORDED | ledger_b27.txt | Registers are matched by instance name, FSM decode or pair rule; an RTL register bit left unpaired becomes a free input, which can only make the proof harder (build14.py lines 1 to 16 in ledger_b27) |
| F4 | RECORDED | ledger_b27.txt | Only the flops and the SRAM instances are cut; nothing else is black-boxed (cut_netlist.py lines 2 and 18 in ledger_b27) |
| F5 | RECORDED | ledger_b27.txt | Invariants (inv EXPR) are assumed on the current state and checked on the next state, and every tie and FSM assumption has its own check (build14.py lines 20 to 22 in ledger_b27) |
| F7 | RECORDED | ledger_b27.txt | Flops are cut into shared state inputs that drive both circuits (build14.py line 5, cut_netlist.py line 5 in ledger_b27), so the proof makes no claim about the initial or unreset state; the 488 unreset flops are a GLS item |
| F9 | RECORDED | ledger_b27.txt | Diode, fill, decap and tap cells are removed before the miter by the DROP pattern (cut_netlist.py lines 9 and 22 in ledger_b27) |
| S2 | RECORDED | ledger_b20.txt, ledger_b26.txt | Power nets in the LVS report: VPWR to VPWR and VGND to VGND 245 matched rows each; "VGND" on 490 lines and "VPWR" on 474; vccd1, vssd1, VDD and VSS also appear. Final result: Circuits match uniquely; Netlists match uniquely. The file does not name the run |
| S3 | RECORDED | ledger_b19.txt | LVS of the parent run (68-netgen-lvs): 11 instances of sky130_sram_1kbyte_1rw1r_8x1024_8, a circuit with 0 device instances (black box); sky130_fd_sc_hd__tapvpwrvgnd_1 also has 0 devices. LVS_INCLUDE_MARCO_NETLISTS false, MAGIC_EXT_USE_GDS false, MAGIC_EXT_ABSTRACT false, EXTRA_SPICE_MODELS null. 14 "No property ... found" lines on 6 sky130_fd_pr device types. The LVS_FLATTEN_CELLS list is cut in the file (line 66) |
| V2 | RECORDED | ledger_b19.txt | RUN_KLAYOUT_DRC true with runset sky130A_mr.drc. KLayout DRC error count 0 in the parent (64-klayout-drc, 841.4 s) and in s2b (19-klayout-drc, 715.04 s) |
| V3 | RECORDED for Magic, OPEN for floating_metal | ledger_b19.txt | RUN_MAGIC_DRC false and MAGIC_DRC_USE_GDS false. KLAYOUT_DRC_OPTIONS is cut after its opening brace (line 74), so the floating_metal value is not in this file |
| V6 | RECORDED | ledger_b19.txt | MAGIC_GDS_POLYGON_SUBCELLS false and MAGIC_INCLUDE_GDS_POINTERS false (lines 70 and 71) |
| PL4 | RECORDED | ledger_b20.txt, ledger_b26.txt, ledger_b27.txt | 44 conb_1 tie cells, 44 outputs used: 11 HI and 33 LO, 1 load each. In the netlist 11 cells connect only HI and 33 only LO, 0 both, 0 neither. The X1 table of ledger_checks_s2b_2026-11-28 counts 33 HI and 11 LO drivers: those are the outputs with no load (this follows from the counts; ledger_b27 line 5 shows one, _29161__3188/HI, on no DEF net). ledger_b19 line 103 is an earlier parse with a wrong histogram, replaced by ledger_b20 |
| PL7 | RECORDED | ledger_b20.txt, ledger_b26.txt | 11 macros; 0 standard cells with their origin inside a macro plus a 10 um halo |
| PL8 | RECORDED | ledger_b19.txt | Detailed placement of the parent (33-openroad-detailedplacement): total, average and max displacement 0.0 um; HPWL 1,009,350.2 um before and 988,171.3 um after (-2.1 %); 9,088 instances mirrored |
| L16 | RECORDED | ledger_b19.txt | One always block with an asynchronous reset in the RTL: rtl/control/rst_sync.v line 9 (posedge clk or posedge rst_async). The file lists asynchronous blocks only; it does not show whether that block also uses a synchronous reset |
| K-12 | RECORDED | ledger_b19.txt, ledger_b29.txt | 239 distinct nets reach flop CLK pins, all driven by clkbuf cells. All 2,775 clock pins trace back to port clk, 0 untraced: 2,748 flops through 7 buffer stages and 5 through 6; 12 SRAM clock pins through 7 and 10 through 6 |
| K9 | RECORDED | ledger_b29.txt | All 2,775 clock pins trace to port clk: 2,748 flops through 7 buffer stages and 5 through 6; 12 SRAM clock pins through 7 and 10 through 6 |
| T3 | RECORDED | sta28/ss50.log, sta28/ff50.log | report_disabled_edges prints 70 lines at ss and at ff. Most frequent reasons: constant 24, HI=1 11, timing_enable_preset_clear_arcs 2 (the OpenSTA variable that turns preset and clear arcs off, default false), then single tie-offs such as s_rresp[1]=0, s_rresp[0]=0 and s_rdata[9]=0; full list in the logs. The three SDCs have 0 set_disable_timing and 0 set_case_analysis lines, so the 70 come from constant propagation and the tool setting (inferred) |
| T5 | RECORDED | sta28/ss50.log, sta28/ff50.log | report_check_types -min_pulse_width -min_period -violators prints no violator lines at ss or ff, 50 % duty. One command covers T5 and T6. Two corners, with the SRAM TT Liberty |
| T6 | RECORDED | sta28/ss50.log, sta28/ff50.log | Same command and result as T5: 0 violator lines |
| T16 | RECORDED | ledger_b28.txt, sta28/ss50.log | 0 group_path lines in both source SDCs (constraints_pnr_t1550.sdc and constraints_t1550.sdc). Listing the path groups failed: sta::path_group_names is not a command in this OpenSTA |
| C2 | RECORDED | ledger_b28.txt | Each source SDC has 2 lines with wildcards: set_input_delay -max 6.0 and -min 0.3 on vclk_host for s_awaddr[*], s_wdata[*], s_araddr[*] and other ports. In the final SDC they expand to 4, 32 and 4 bits, the full widths of the netlist ports [3:0], [31:0] and [3:0] |
| K5 | RECORDED | sta28/ss50.log, sta28/ff50.log | report_clock_skew on clk at 50 % duty. ss: setup skew 1.3134 ns (source latency 3.3241 at _29428_/CLK, target latency 2.4494 at u_feat_buf.g_sram[6].u_sram/clk1, uncertainty 0.5000, CRPR -0.0613); hold skew -1.3460 ns (source 2.3714 at u_feat_buf.g_sram[2].u_sram/clk1, falling edge, target 3.3243 at _29781_/CLK, uncertainty -0.2500, CRPR -0.1432). ff: setup skew 0.8556 ns and hold skew -0.6536 ns, both between flops. The skew figures include the clock uncertainty. vclk_host has no launch and capture paths |
| C16 | RECORDED | ledger_b28.txt, sta28/ | Clock 15.5 ns with high time 6.2, 7.75 and 9.3 ns (40, 50 and 60 % duty). Worst setup at ss 0.7534, 0.7534 and 0.6997 ns; at ff 4.4578, 4.4578 and 3.6969 ns. Worst hold 0.1748 ns at ss and 0.0643 ns at ff for all three. TNS 0 in all six. ss50 and ff50 equal the flow metrics: setup max_ss 0.7534, hold max_ss 0.1748, setup max_ff 4.4578, hold max_ff 0.0643 (ledger_b21 lines 86, 87, 95 and 96). Scope: max SPEF and the SRAM TT Liberty at both corners |
| D3 | RECORDED | ledger_b2.txt of ledger_checks_s2b_2026-11-30 | 0 (line 46); the file records the count only |
| E8 | RECORDED | ledger_b2.txt of ledger_checks_s2b_2026-11-30 | 0 seed keys (line 50) |
| E11 | RECORDED | ledger_b2.txt of ledger_checks_s2b_2026-11-30 | CRLF count 0 (line 51) |
| P17 | RECORDED | ledger_b2.txt of ledger_checks_s2b_2026-11-30 | design__instance__utilization 0.627607 and design__instance__utilization__stdcell 0.164375 (lines 48 and 49) |

## STA run (sta28/)

run.sh runs sta28.tcl six times, rc 0 each (ledger_b28 lines 15 to 20). Each run reads one standard-cell Liberty (ss_100C_1v60 or ff_n40C_1v95), the SRAM TT_1p8V_25C Liberty, the final netlist, the max SPEF and one of sdc_40.sdc, sdc_50.sdc and sdc_60.sdc. The three SDCs differ only in the waveform of clk and vclk_host: {0 6.2}, {0 7.75} and {0 9.3}. ss50 and ff50 also run the T3, T5 and T6, T16, K5 and C2 sections; the other four print worst slack and TNS only. Lines 7 to 10 of each log warn that the tap, decap and fill cell modules are not found and are read as black boxes.

## s2b log sweep (ledger_b21 to ledger_b25)

ledger_b22 is the digest run that completed: s2b has 218 log files, 3,687,477 lines and 2,059 issue lines in 16 patterns (0 errors, 1 signal, 15 warnings). The parent p119_final_t1550 has 427 files and 135,781 issue lines in 23 patterns, with 1 error. The class column says what the files show; "inferred" marks a reading that the files do not show directly.

| # | Count | Message | Class |
|---|---|---|---|
| 1 | 1,584 | timing report line with VIOLATED slack | ledger_b23 counts 792 and finds them in 6 checks.rpt files. 792 = 220 x 3 + 60 + 45 + 27, the max-slew counts per corner in the s2b metrics (ledger_b21 lines 64 to 69) and in waiver W-SLEW (ledger_b22 line 70); 1,584 = 2 x 792. That the 792 are the W-SLEW pins is inferred from the counts |
| 2 | 373 | cell sky130_sram_1kbyte_1rw1r_8x1024_8_contact_14 placed on top of itself | Magic reading the SRAM macro GDS; the parent has the same 373. Inside the macro (inferred) |
| 3 | 18 | There are 44 unconstrained endpoints | Known: LIM-14 (docs/WAIVERS.md:24) |
| 4, 7, 8 | 18, 9, 9 | path to 08-openroad-fillinsertion/mnist_cnn_top.nl..., text cut by the digest | The sta28 logs show warnings of the same form for tap, decap and fill modules read as black boxes (lines 7 to 10); that these are the same warnings is inferred |
| 5 | 13 | ORD-0039 .openroad ignored with -python | OpenROAD start-up notice |
| 6 | 9 | ODB-0220, LEFPARS-2008: NOWIREEXTENSIONATPIN is obsolete | LEF syntax notice |
| 9, 12 | 9, 3 | virtual clock vclk_host can not be propagated (corner.tcl line 44; STA-0450) | vclk_host is a virtual clock with no network (inferred) |
| 10 | 4 | Calma reading is not undoable | Magic notice on GDS read |
| 11 | 3 | STA-1140 on sky130_sram_1kbyte_1rw1r_8x1024_8_TT_1p8V_25C.lib line 1 | ledger_b23 line 6; the message text after the library name is cut |
| 13 | 2 | KLayout: Skipping 235/4 | In the XOR step logs (s2b 17-klayout-xor, parent 62-klayout-xor; ledger_b25), not in DRC; 81/14 is skipped the same way (ledger_b23 line 14). The s2b XOR log prints XOR differences: 0 (ledger_b25 line 10) |
| 14 | 2 | netgen command 'format' use fully-qualified name | Netgen notice |
| 15 | 2 | A case-insensitive file has been read | Netgen reads the Verilog case-insensitively |
| 16 | 1 | Cell 'mnist_cnn_top' has (32) output pin(s) without antenna diffusion information | Not traced in ledger_b21 to ledger_b25 |

Other lines in the sweep:

- flow__warnings__count is 1 in the s2b metrics; the warning text was not found (ledger_b22 line 54).
- Antenna. The s2b metric antenna_diodes_count is 443, the value in state_out.json of parent steps 42 to 44 (ledger_b23 lines 39 to 43). The parent DEF at step 43 and the parent final DEF have 490 diode_2 (ledger_b24, ledger_b25). The s2b final DEF has 615: 568 numbered ANTENNA_n and 47 named after a pin, for example ANTENNA_hold97_A (ledger_b22 line 61, ledger_b25). Antenna violating nets 0 and pins 0; s2b 02-openroad-checkantennas-1 found 0 net and 0 pin violations.
- Parent only. ERROR "The network is combinational" is an ABC line in the parent synthesis log, line 5985, after DELAY_3.abc is sourced (ledger_b23 lines 15 to 22); s2b has 0 errors. GRT-0097 "No global routing found for nets" (3) is printed before the min.rpt report_checks in the parent (ledger_b23 lines 23 to 38).

## Files

- ledger_b18.txt to ledger_b29.txt: copies of the files written on 30 Nov from 21:02 to 23:27. ledger_b19.txt differs only on line 114 (K-12).
- ledger_b21.txt: the digest stopped on a regular expression in the benign list (lines 6 to 43); its metrics part (lines 45 to 103) is used above. ledger_b22.txt is the run that completed.
- ledger_b29.txt also records P14 (SRAM distances to the die edges) and Y8 and Y12 (synthesis statistics), which have no rows here, and K9, which has its own row. Its P15 part failed: 0 pins parsed, then a ValueError on 'li1' (lines 14 to 18).
- sta28/: run.sh, sta28.tcl, sdc_40.sdc, sdc_50.sdc, sdc_60.sdc and the six logs.
- Some files keep absolute paths under /home/ak_4682 as the tools wrote them; ledger_b21.txt line 2 names a script under /mnt/c/Users.
- MANIFEST.sha256: sha256 of every other file in this folder.
