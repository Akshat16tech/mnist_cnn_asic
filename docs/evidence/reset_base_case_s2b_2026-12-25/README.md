# Reset base case of the RTL to synthesis proof, s2b

The main proof (equivalence_s2b_2026-10-29 and the equiv_casesplit folders) assumes 453 register ties, 18 invariants and 6 FSM rules. This run checks that they hold in the first state after reset, on synthesis netlist a0bf2e0802fbd65d, with nothing assumed about the state before it.

Result: 0 of the 453 ties, 0 of the 18 invariants and 0 of the 6 FSM rules fail, and none is undecided. With reset left out, 452 of them fail (432 ties, 18 invariants, 2 FSM rules), so the check can fail.

33 other checks are SAT in the base case: 2 flop inputs, 28 SRAM pins and 3 output ports (sat_base.tsv). They compare logic in the first clock with rst_synced high, before the rules hold. From the next clock on the rules hold and the main proof covers all 6,092 checks. This needs rst_synced high for two clock edges; reset_assertions_rtl_2026-12-25 checks that on the RTL. As in the main proof, matching flops start with equal values in both designs.

Files: base_run.sh is the script, summary.txt the count per kind of rule. inputs.sha256 lists the inputs and the larger files kept outside git. Run time 68 s, Yosys 0.65+57.
