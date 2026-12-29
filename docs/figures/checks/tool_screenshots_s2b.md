# OpenROAD and KLayout tool screenshots of the s2b layout of record

Notes for rows S7 to S10 of ../FIGURES.md. check_tool_screenshots.py rebuilds every number quoted below for S9 and S10 from the final DEF, heatmap_vss.csv, the two edge source files of docs/evidence/ir_em_s2b_210_2026-11-28 and strip_imgbuf_s2b.txt; its output is check_tool_screenshots_s2b.txt (22 pass, 0 fail).

## S9: 03_floorplan/02_tool_openroad_floorplan_s2b.png

![OpenROAD GUI view of the SRAMs and the power grid](../03_floorplan/02_tool_openroad_floorplan_s2b.png)

Caption:

> OpenROAD GUI view (build ad808fd) of the final odb of p119_final_t1550_s2b: the 11 SRAMs and the VDD and VSS power grid shown; standard cells and signal and clock routing hidden. VDD and VSS are each a single pin whose shapes are the whole met4 and met5 grid (243 and 240 shapes); the triangles along the north and south edges and the single one on the east edge are the GUI's pin markers for these two pins. The 88 signal pins (met2, all on the north edge) are hidden with the signal nets.

Made by tool_s4.tcl with OpenROAD ad808fd in -gui mode under WSLg; log tool_s4_log.txt. Its display settings and their results are in that log. This build has no display control for pin markers (Misc/Pins and Misc/IO pins fail with GUI-0013), so the markers stay on.

Pin facts from the final DEF (check lines "VDD shapes", "VSS shapes", "signal pins"):

- VDD: one pin, 243 shapes, 186 on met4 and 57 on met5.
- VSS: one pin, 240 shapes, 185 on met4 and 55 on met5.
- 88 signal pins, each a single met2 shape, all on the north edge.

Marker positions measured on the PNG at about 0.98 px per um, within about 20 um: along the south edge at y 20 to 40 um, x 91 to 2,051 um, about 120 marks; just outside the die top at y about 2,080 um, x 85 to 2,057 um, about 107 marks; one large mark just outside the east edge at x about 2,113 um, y about 1,060 um. None lie inside the core. They are not tied to single pin shapes.

The PDN met4 straps stop 10 um outside each SRAM, leaving short met4 stubs. Vertical met4 segments shorter than 100 um in the final DEF, by net and y range (check lines starting STUB):

| net | y range (um) | stubs |
|---|---|---|
| VDD | 32.40 to 85.33 | 48 |
| VDD | 532.11 to 550.45 | 24 |
| VDD | 1016.27 to 1040.05 | 24 |
| VDD | 1505.87 to 1521.49 | 24 |
| VDD | 1987.31 to 2026.64 | 36 |
| VSS | 32.40 to 85.33 | 48 |
| VSS | 532.11 to 550.45 | 24 |
| VSS | 1016.27 to 1040.05 | 24 |
| VSS | 1505.87 to 1521.49 | 24 |
| VSS | 1987.31 to 2026.64 | 36 |

## S10: 09_power_ir/03_tool_openroad_irdrop_vss_s2b.png

![OpenROAD GUI heat map of static VSS IR drop on met1](../09_power_ir/03_tool_openroad_irdrop_vss_s2b.png)

Caption:

> OpenROAD GUI view (build ad808fd) of static VSS IR drop on met1 for p119_final_t1550_s2b, ff_n40C_1v95 at 1.95 V, vectorless default activity. Colours span 0 to 1.96 mV over 16,700 tiles of 10 um (mean 1.03 mV), blue low to dark red high, in the GUI's default palette; the values come from the heat-map dump heatmap_vss.csv. The worst drop sits in the centre of the core logic. A second strip of high drop runs along the north edge above the image buffer, up to 1.70 mV at x = 1,310 um; in the outer 60 um of the other edges the peak is 0.49 mV (south), 0.07 mV (east) and 0.09 mV (west). The analysis places its supply sources on the west and east edges only (52 + 52 VSS, 53 + 53 VDD, file vsrc_edge_VSS.loc and vsrc_edge_VDD.loc), so the 1.70 mV point at x = 1,310 um is about 740 um from the nearest source, on the east edge; the strip above the image buffer holds 210 standard cells, 62 of them flops, fed through 11 met4 stubs between y = 1,987 and 2,027 um. Pink blocks are the 11 SRAM macros. VSS results from multithreaded PSM vary slightly between runs (see the IR evidence README); this run's worst case is 1.96 mV.

Made by s5c.tcl (docs/evidence/ir_em_s2b_210_2026-11-28) with OpenROAD ad808fd in -gui mode under WSLg, after the static IR run of ir_setup_s5c.tcl; log s5c_log.txt there. The saved image irdrop_plain.png (4180 x 2266 px, sha256 prefix 9627ec6649c36172) was cropped by hand to 2106 x 2080 px; a second save with the heat map forced on by -display_option gave a byte-identical file. This run is row GUI 2 of the IR evidence README; the headline VSS value stays 2.001 mV (run 2, figure S5), and this run's 1.959 mV is one of the seven runs.

Numbers from the heat-map dump and the source files (check_tool_screenshots_s2b.txt):

- 16,700 tiles of 10 um, 0 to 1.959 mV, mean 1.0272 mV; worst tile at (1,110, 1,110) um.
- North strip (y from 1,977.63 um) worst 1.703 mV at x 1,310 um.
- Outer 60 um of the die edges: peak 0.492 mV south, 0.074 mV east, 0.094 mV west; the band is y up to 60 um, x from 2,024.08 um and x up to 60 um of the 2,084.08 x 2,058.56 um die.
- Sources: 52 + 52 VSS and 53 + 53 VDD, all within 100 um of the west or east die edge; the nearest VSS source to the 1.703 mV tile is on the east edge, about 740 um away (exact value in the check).
- Strip above the image buffer (strip_imgbuf_s2b.txt): x 1,061.22 to 1,516.52 um, y 1,977.63 to 2,058.56 um; 210 standard cells, 62 of them dfxtp flops; 11 met4 stubs per net ending at y 2,026.64 um, at the same x as the DEF.

## Raw KLayout renders

03_floorplan/07_tool_klayout_sram_weight0_s2b.png and 04_power_grid/03_tool_klayout_pdn_landing_s2b.png are the crop_render_depth.py outputs behind S7 and S8, before labels; render logs crop_sram_weight0_render.txt and crop_pdn_landing_render.txt, label logs crop_sram_weight0_label.txt and crop_pdn_landing_label.txt. The crop scripts were copied from the working folder under new names; paths inside them still point to that folder.
