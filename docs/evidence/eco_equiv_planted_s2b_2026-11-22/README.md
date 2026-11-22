# Metal-only ECO equivalence with a planted change (s2b)

Two copies of the final s2b netlist, each with one edit made by `gen2.py`:

- benign: `_14627_` nand2_1 inputs A and B swapped (`diff_benign.txt`, 4 lines)
- planted: `_14935_` mux2_1 inputs A0 and A1 swapped (`diff_planted.txt`, 4 lines)

`cec_a30.sh` is the synthesis-to-final script from equivalence_s2b_2026-10-29 with gold set to
the final s2b netlist, gate to the benign copy and canary to the planted copy. All three are cut
at the flops (`cut_netlist.py`), flop and SRAM instance names match in all three, then a Yosys
miter and ABC iprove.

| Miter | Result | Time |
|---|---|---|
| final vs benign | UNSATISFIABLE (equivalent) | 2.39 s |
| final vs planted | SATISFIABLE (difference found) | 0.02 s |

Whole run 143 s (`result.csv`).

An earlier attempt with EQY on the same pair was stopped. On the flat netlist its partition step
wrote 63.1 GB of "Found N po matches" lines in about 12 hours without finishing
(`eqy_partition_head.txt`, `eqy_partition_tail.txt`).
