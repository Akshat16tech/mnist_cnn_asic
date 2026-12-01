# Place and route checks on the s2b layout, 1 Dec

The scripts in this folder were run on 1 Dec 2026 from 15:17 to 15:33 (run3.out lines 1 and 5) on the final DEF, the final netlist (sha256 23871c2910780f15) and the post-route STA reports of p119_final_t1550_s2b. checks.py derives each result a second way and writes check_*_s2b.txt: R12 7 pass, R3 3 pass, PL10 4 pass, PL5 4 pass, 0 fail. IDs are from the issue list.

| ID | Result | Files |
|---|---|---|
| R12 | Routed wire per layer from the NETS section of the final DEF (special nets excluded; 24,075 nets, all routed, 0 diagonal segments). In r12.json each layers entry is the pair [preferred, non-preferred]: r12.py lines 19 to 21 split every segment along the preferred direction read from the technology LEF, and lines 27 and 30 print the two in that order, so the second element is the wrong-way length. Wrong-way wire is 19,498.1 of 1,260,074.8 um (1.55 %): met1 13,732.5 of 524,119.1 um (2.62 %), met2 0.93 %, met3 0.37 %, met4 0.10 %, met5 0. met1 and met2 carry 87.0 % of the wire (41.59 % and 45.39 %). The DEF total equals the s2b route wirelength of 1,260,074 um (plan item 02-050); metrics.json in the s2b run folder gives 1,225,395 um, the value of the parent run (W-ECOMET). met5 power straps block 15.37 % of the met5 tracks (D10). The cause of the 87.0 % is not established. Context only: the SRAM LEF OBS covers 99.5 % of the macro on met1 and on met2 (one rectangle each), 96.8 % on met3, 96.9 % on met4 and 0 % on met5 (docs/evidence/pd_details_s2b_2026-11-26, README.md:33 and excerpts/sram_lef_obs.txt:2-6), so routing over the SRAMs is blocked on met1 to met4 and this share comes from the logic region. Candidate causes, not measured: the net length distribution and the global route layer adjustments. | r12_layers.txt:2-9; check_r12_s2b.txt:1-19; r12.json |
| R3 | Routed length against the half-perimeter (HPWL) of the net pins; for 2 and 3 pin nets HPWL is the minimum length. Nets on the top 100 setup paths at max_ss (max.rpt) and the top 100 hold paths at max_ff (min.rpt) of the 11-openroad-stapostpnr step. Setup: 45 of 531 nets are above 1.5 (27 clock, 18 data); on paths 1 to 6 there are 4, three clock nets and the data net net2934 (1.59, path 1, slack 0.753 ns). Four buffer-to-buffer nets (net1758, net1734, net1712, net1730) on paths from u_feat_buf g_sram[3] and g_sram[4] are 937 to 964 um long, 450 to 467 um over HPWL, slack 2.398 to 2.994 ns; each connects a buffer output, a buffer input and a diode in the final netlist, and that these buffers sit on the SRAM output path is inferred from the path start points. Hold: 73 of 375 nets are above 1.5 (65 clock, 8 data, 2.1 to 44.7 um over HPWL). For nets with more than 3 pins HPWL is below the minimum tree length, so a ratio of 1.5 to 2 on multi-pin nets (net2934 with 11 pins, clock leaves with 14 to 17) is mostly geometry, not detour; on hold paths extra wire adds delay and helps hold. Over all 23,956 nets the median ratio is 1.001 and the maximum 3.499; 5,533 route under 0.9 x HPWL because pin centres are not the access points. | r3_timing.txt:1-140; r3_detour.txt:2-16; r3_hist.png; check_r3_s2b.txt:1-5 |
| PL10 | Standard-cell density in 50 um bins (42 x 42) over the final DEF: 24,051 functional cells, 265,424.6 um2. 963 of 1,764 bins are reported (at least 25 % of the bin outside the SRAMs). Maximum 0.6466 at x 1300 to 1350, y 1000 to 1050 um; p99 0.596; 0 bins above 0.7. | pl10_density.txt:2-9; pl10_density.png; pl10.json; check_pl10_s2b.txt:1-8 |
| PL5 | 2,254 of 24,051 functional cells can be attributed to a module, through an output net with a hierarchical name; synthesis is flattened, the same cause as Y8 (ledger_checks_s2b_2026-12-01). The rms spread of attributed cells about their centroid is 91 to 191 um: 91.3 um for u_feat_buf (21 cells) to 190.5 um for u_conv (876 cells); u_rst_sync is 1 cell. u_axi lies at y 1991.04 to 2023.68 um, next to the signal pins at y 2057.56 um (P15). | pl5_modules.txt:2-29; pl5_modules.png; check_pl5_s2b.txt:1-7 |
| D10 | Power straps against routing tracks from the final DEF and the technology LEF: met4 2,265 tracks, 54 straps 3.0 um wide, 176 tracks blocked (7.77 %); met5 605 tracks, 108 straps 3.0 um wide, 93 tracks blocked (15.37 %). | d10_straps.txt:1-2 |

## Notes

- r3_timing.txt is a copy of ~/s_w11/v3/out3/r3_timing.txt (sha256 3712cd341c042a6a05c3f8391d3ec3e9164ab4551778fdffec9164496f158cfa) with 2 absolute paths shortened: the repository prefix removed and the rest written as ~/; nothing else differs.
- run3.out is a copy of ~/s_w11/v3/out3/run3.out (sha256 4d88b6081affcb7ebb21d3adacafcc8a609391d001c0305dac88f5efb1c41026) with 3 absolute paths shortened: the repository prefix removed and the rest written as ~/; nothing else differs.
- sta_step_listing.txt lists the STA step folder that R3 read; the 9 corner folders are in it.

## Regenerated, not committed

checks.py reads these files, so run the scripts before checks.py.

- pl10_density.npy (14,240 bytes, from pl10.py): sha256 5b6dbaeebb5ed134745ff5f6704487f92db0380e450b24a7ae8dd62bc78a537e
- pl10_func_area.npy (14,240 bytes, from pl10.py): sha256 b6013afe77cec8266a9779d8a49c76974f47a0b74f0d582eb4737b14fa63ec7c
- pl5_assign.json (913,027 bytes, from pl5.py): sha256 ea99d7b44bda90d9dc92ceadb48bfe03d003cf59b7d17cc97c0c18eedb91bd24
- r3_rows.json (2,052,392 bytes, from r3.py): sha256 8a20071effe5d5e67edd755f0163d4162d8634696418060d72a557c61b96c743

## Files

- Scripts: defparse.py (DEF and LEF parser), r12.py, r3.py, r3t.py (R3 on the timing paths), pl10.py, pl5.py, d10.py, checks.py.
- Results: r12_layers.txt, r12.log, r12.json, r3_detour.txt, r3.log, r3_timing.txt, r3_hist.png, pl10_density.txt, pl10.log, pl10.json, pl10_density.png, pl5_modules.txt, pl5.log, pl5_modules.png, d10_straps.txt, check_r12_s2b.txt, check_r3_s2b.txt, check_pl10_s2b.txt, check_pl5_s2b.txt, sta_step_listing.txt, run3.out.
- MANIFEST.sha256: sha256 of every other file in this folder.
