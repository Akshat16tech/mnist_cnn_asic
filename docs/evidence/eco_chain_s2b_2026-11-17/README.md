# ECO hash chain of the s2b layout

ECO input to GDS. Full sha256 for every file is in chain.tsv; the ECO folder files and the run views are not committed.

| Stage | File | sha256 (first 16) |
|---|---|---|
| ECO input, step-43 output | eco_p119_t1550_s2b/in.odb (local ECO folder, not committed) | 766918bb6af7921f |
| detailed route in the ECO | drt1.odb | c8019f002d2f2dc0 |
| antenna loop 1 | loop1.odb | 952c407da7c1dd06 |
| antenna loop 2 | loop2.odb | 57594d684d7097bd |
| ECO output | eco.odb (same bytes as loop2.odb) | 57594d684d7097bd |
| resume input, step 01 | odb named in resume_state_in.json | 57594d684d7097bd |
| final netlist | final/nl/mnist_cnn_top.nl.v | 23871c2910780f15 |
| final GDS | final/gds/mnist_cnn_top.gds (same bytes as final/mag_gds) | 1fcb24d6a591cd39 |

The final DEF, odb, powered netlist, 3 SPEF corners and 9 SDF corners are listed in chain.tsv. final/klayout_gds is the KLayout stream of the same layout (4c77f84198b8a4e7).
final/metrics.json: LVS 0 on all 7 counts, route DRC 0, KLayout DRC 0, antenna 0, 47,459 instances (47,448 standard cells and 11 SRAMs).
Checks of the final layout in this repo: 9-corner STA 80d5bbf; cause of the 44 unconstrained endpoints d6b2848; equivalence of the synthesis and final netlists b6403e0; hybrid Magic DRC on the DEF 7495944, its canary 5aea9f8 and 35ea6c0; Magic DRC on the GDS with the SRAMs as abstracts and its canary 200b2d7.
The ECO scripts and lists are in scripts/eco/p119_t1550 (7e4cd32, renames e0a625e). A check-only replay on the 28 Oct run reaches tier 1: odb sha equal and 436 of 436 name rows.
Tools: OpenLane 2.3.10, OpenROAD ad808fd83c07, Magic 8.3.489, open_pdks 0fe599b2.
Not covered here: an XOR of the layout before and after the ECO, and a clean rebuild compared with this GDS.
