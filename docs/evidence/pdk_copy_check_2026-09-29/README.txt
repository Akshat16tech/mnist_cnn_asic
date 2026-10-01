PDK copy check, 2026-09-29 (Steps 639 to 642)

Question: the login shell exports PDK_ROOT=~/OpenLane/pdks (~/.bashrc line 120), and its sky130A link resolves to open_pdks 78b7bc32. The flow runs use 0fe599b2. Did any number in this repo come from 78b7bc32?

Answer: no.

1. Run 10 (so_ef854d9) resolved.json names the volare 0fe599b2 sky130A path 929 times and sets PDK_ROOT to that version folder. Its hd libraries are tt_025C_1v80, ss_100C_1v60 and ff_n40C_1v95.
2. 0fe599b2 against 78b7bc32, 618 files (hd liberty, hd techlef, magic, klayout tech, SRAM views): 60 differ (differing_files_0fe599b2_vs_78b7bc32.txt, changed lines per file).
3. In the three libraries the flow uses, only 6 lines of each 0fe599b2 file are missing from the 78b7bc32 file, all related_ground_pin VGND changed to VNB. Every other line of the 0fe599b2 file is present in 78b7bc32. tt and ss add 6 related_bias_pin lines. ff adds 459,501 lines, 55,490 of them inside ccsn groups (current-source noise data). Not checked: whether every added ff line belongs to a ccsn group.
4. 78b7bc32 has no SRAM mag views (147 files), 1 fewer SRAM maglef file and no rram tlef files.
5. 32 repo files mention PDK_ROOT or OpenLane/pdks (counts.txt). 28 name the 0fe599b2 path; none names 78b7bc32 or the pdks/sky130A link. scripts/magic_drc_hybrid.sh reads PDK_ROOT from the run's resolved.json (line 19), and the run 5 hybrid DRC summary records the 0fe599b2 path. The floorplan pin map read the SRAM LEF through the 0fe599b2 path (pin_map.txt line 1). The Magic stream-out fix summary quotes magicrc lines that Magic resolves with the PDK_ROOT the flow sets.

Correction: a status note of 2026-09-29 said the floorplan pin map read 78b7bc32. pin_map.txt line 1 shows it read 0fe599b2.

Still open: PDK_ROOT in ~/.bashrc points at 78b7bc32. A new hand run that relies on it gets CCSN-extended ff data and no SRAM mag views. Repoint it before the next hand run.
