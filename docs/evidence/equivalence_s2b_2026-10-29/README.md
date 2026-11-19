# Equivalence of the s2b netlists

Two proofs. synthesis_to_final compares the synthesis netlist with the final s2b netlist. rtl_to_synthesis compares the RTL with the synthesis netlist. The large intermediate files are not committed. EXTERNAL.txt lists all 74 of them, the miter BLIFs among them, with their sha256.

## synthesis_to_final

cec_s2b.sh cuts both netlists at the flops (cut_netlist.py), builds a Yosys miter and runs ABC iprove on it. The miter is UNSATISFIABLE, so the two netlists are equivalent. A canary copy with instance _22712_ changed from and2_1 to or2_1 gives SATISFIABLE. prediction.txt was written before the run. The run took 65 s (result.csv).

## rtl_to_synthesis

build14.py pairs every flop of the synthesis netlist with its RTL register bit and checks each next-state function on its own, 6,092 checks in all. The pairing rules are in pairs16.in and pairs17.in.

Run 16 returned SAT on the gate miter. pairs17.in adds twin rules that pairs16.in lacks: rq_m_r bits that are equal in all three requantizer constants (25890, 27743, 11882) share one flop in the netlist, and rq_prod_r bits above 49 are copies of the sign bit. The comments in pairs17.in give the source lines. With these rules, run 17 has 0 SAT, 6,037 UNSAT and 55 undecided checks (stat_gate.txt). The port and FSM canaries (canary.txt) return SAT in both runs.

The 55 undecided checks were then run one at a time with ABC iprove at 600 s each (prove_undec.py; prediction_undec17.txt was written before the run). 37 are UNSAT, 18 timed out and none is SAT. In all, 6,074 of the 6,092 checks are proven and 18 are not. All 18 are bits 23 to 40 of u_fsm.rq_prod_r, the product register of the requantizer multiplier. undec_prove17/result.tsv lists them.

rq_prod_toggle_2026-11-17 has its own README.
