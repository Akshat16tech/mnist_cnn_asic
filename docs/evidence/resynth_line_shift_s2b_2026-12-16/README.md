# Synthesis repeated, and with a comment line added

Three runs of the flow up to synthesis on 2026-12-16, each on its own copy of the repo, with Yosys 0.46 (git sha1 e97731b9). They ask whether synthesis repeats, and how much a change that is not logic can move the cell count.

| Run | RTL | Netlist sha256, first 16 | Cells | Flops | SRAMs |
|---|---|---|---|---|---|
| control | tag signoff-15p5ns-s2b | a0bf2e0802fbd65d | 17,316 | 2,753 | 11 |
| head | HEAD on 2026-12-16 | a0bf2e0802fbd65d | 17,316 | 2,753 | 11 |
| probe | control, plus one comment line at the top of each file | 3be189444fb835e6 | 17,251 | 2,754 | 11 |

Cells are all instances in the netlist, SRAMs included. control and head give the same netlist, a0bf2e08, byte for byte, although rtl/mac/mac_array.v is not the same file: 0477b9f6 in control, c161850e in head. The two differ only in comments. It is also the netlist recorded for the layout of record (docs/DECISIONS.md, row "Synthesis of the HEAD RTL").

probe is the canary: it shows that the comparison can fail. The added line shifts every line number by one and changes nothing else, and the netlist is another one, 3be18944, with 65 cells fewer and one flop more. So a difference of that size between two RTL versions does not show that the logic changed.

Limits: one probe. Its netlist was not checked for equivalence, and it was not placed or routed. Why the line shift changes the result was not looked into.

Counts of each cell type are in cells_control.txt, cells_head.txt and cells_probe.txt. The three .log.gz files are the full flow logs. inputs.sha256 has the sha256 of each netlist, RTL file and unpacked log; the netlists and the probe RTL are not in git.
