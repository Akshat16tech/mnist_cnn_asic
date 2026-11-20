# Signoff checks of run so_4187da2 (run 6)

summary.txt lists the signoff metrics of run so_4187da2 (RC calibrated, OpenLane Magic DRC off, weight banks N, macro mode). KLayout DRC, LVS, XOR and route DRC are 0, and setup and hold are met at the three tt corners (setup worst slack 10.237 to 10.399 ns, hold 0.666 to 0.69 ns). There are 225 max-slew violations, 220 of them on SRAM address pins against the 0.04 ns table limit, 1 max-cap and 22 max-fanout violations, and 52 antenna nets. The hybrid Magic DRC (magic_drc_hybrid.rpt) reports COUNT 0.

This run predates the layout of record.
