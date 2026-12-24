# Synthesis repeated, and with a comment line added

Three runs of the flow up to synthesis on 2026-12-16, each on its own copy of the repo, with Yosys 0.46 (git sha1 e97731b9). They ask whether synthesis repeats, and how much a change that is not logic can move the cell count.

| Run | RTL | Netlist sha256, first 16 | Cells | Flops | SRAMs |
|---|---|---|---|---|---|
| control | tag signoff-15p5ns-s2b | a0bf2e0802fbd65d | 17,316 | 2,753 | 11 |
| head | HEAD on 2026-12-16 | a0bf2e0802fbd65d | 17,316 | 2,753 | 11 |
| probe | control, plus one comment line at the top of each file | 3be189444fb835e6 | 17,251 | 2,754 | 11 |

Cells are all instances in the netlist, SRAMs included. control and head give the same netlist, byte for byte; their RTL differs only in comments of rtl/mac/mac_array.v. It is also the netlist recorded for the layout of record (docs/DECISIONS.md, row "Synthesis of the HEAD RTL").

In probe the added line shifts every line number by one and changes nothing else. The netlist has 65 cells fewer and one flop more. So a difference of that size between two RTL versions does not show that the logic changed.

Limits: one probe. Its netlist was not checked for equivalence, and it was not placed or routed. Why the line shift changes the result was not looked into.

Counts of each cell type are in cells_control.txt, cells_head.txt and cells_probe.txt. inputs.sha256 lists the netlists, RTL files and logs, which are not in git.
