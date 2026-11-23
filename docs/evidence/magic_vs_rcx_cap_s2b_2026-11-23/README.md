# Magic vs OpenRCX net capacitance (s2b)

Magic 8.3.489 extraction of the signoff GDS with capacitance and coupling on:
`scripts/ext_cap.tcl` is OpenLane's extract_spice.tcl with the three changes in
`scripts/ext_cap_vs_openlane.diff` (capacitance and coupling on, `ext2spice cthresh 0`,
`ext2spice hierarchy off`). The SRAM macros were read from GDS and extracted with their
internals. Output 1,760,092,161 bytes, 3,904,319 capacitor lines (`excerpts/spice_and_spef.txt`).

`scripts/cmp_cap.py` sums every Magic capacitor into both of its nodes and compares the total
per net with the D_NET total of the OpenRCX SPEF of record (`PIN_CAP NONE`), for nets named in
both: 24,043 of 24,075 SPEF nets (`cmp_nom.txt`, `cmp_min.txt`, `cmp_max.txt`).

| SPEF | median Magic/RCX | p10 | p90 | largest 200 nets: median (min, max) |
|---|---|---|---|---|
| min | 2.1265 | 1.4364 | 3.5948 | 1.1346 (0.7022, 1.2659) |
| nom | 1.8918 | 1.2840 | 3.2196 | 1.0312 (0.6663, 1.1549) |
| max | 1.7167 | 1.1642 | 2.9041 | 0.9641 (0.6484, 1.0853) |

On the 200 largest nets the two extractors agree to a median ratio of 1.0312 at nom, and the nom
SPEF sits between min and max. The all-net median is set by short nets: the ten largest ratios
at nom are nets of 0.06 to 0.19 fF in the SPEF against 0.92 to 2.56 fF in Magic. Magic counts the
metal inside the standard cells that belongs to each net and the SPEF does not (inferred; not
split per net).
