# Outputs of five checks on the layout of record

Each file has the command, its output and its exit code. The runs are from 28 December 2026.

| File | Review row | Result |
|---|---|---|
| cell_exclusions.txt | F13-6 | The synthesis netlist and the netlist of the parent run have 0 excluded cells. The netlist of record has 7 buf_16 from the PDK list drc_exclude.cells, so the check exits 1 there (W-DONTUSE in docs/WAIVERS.md) |
| env_check.txt | F30-6.3 | 20 of 20 checks pass with the argument gls: the tools and packages, OSS-CVC 7.00b, EQY and z3 among them, and the hashes of the gate-level netlist, cell library and SRAM model |
| ppa_table.txt | F05-S17 | Area, slack and power of p119_final_t1550_s2b, with the metrics.json key of each number |
| scans.txt | F22-48 | The command block of docs/VERIFY.md has 36 PASS and 0 FAIL at the commit named in the first line; the word scan and the count of attribution lines are above it |
| path_depth.txt | F33-L5.2 | Setup at max_ss: median 15 cells, worst path 34. Hold at max_ff: median 2, highest 6. Each report has 1,000 paths |

path_depth.awk counts the cells between the start and the end of a path, buffers included. The two timing reports are not in git; path_depth.txt has their sha256.
