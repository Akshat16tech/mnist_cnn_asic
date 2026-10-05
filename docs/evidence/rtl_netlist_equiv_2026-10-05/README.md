# RTL vs synthesis netlist: register-cut equivalence

Claim: the synthesis netlist (027c3a48, the netlist that place and route started from) is equivalent to the RTL
for every input from every state reachable after reset, under the assumptions listed below. The signed-off
final netlist follows by the earlier netlist-to-netlist equivalence (D-054).

## Method
- Both designs cut at every flop and SRAM: shared state inputs, one check per netlist flop D and clock pin,
  SRAM input port and block output (results/checks.tsv). Yosys builds one miter; ABC decides each check.
- Flop correspondence: by name, by the one-hot FSM re-encoding read from the synthesis log, by explicit pairs,
  or by D-cone (results/pairs.tsv lists every flop and RTL bit with its class).
- Synthesis removed or merged some registers. Each such RTL bit is tied to a constant or to an equal register
  bit, and 18 invariants describe reachable values (rules/pairs.in: 16 const, 18 inv, 38 twin).
  Every tie, invariant and FSM-legality rule is assumed on the current state and checked on the next state
  (induction step), and checked again on the first state after reset with nothing assumed (base case).

## Results
| Check | Result | File |
|---|---|---|
| Gate miter, ABC &sat per check | checks 5736: SAT 0, UNSAT 5704, UNDEC 32 | results/stat_gate.txt |
| Gate miter, whole-miter iprove | UNSATISFIABLE  Time =   296.70 sec | results/run14.log |
| Undecided checks proved one by one | 32 UNSAT, slowest 25 s | undec/result.tsv |
| Assumptions satisfiable (vacuity 1) | assumption net valid: cone 1078 gates, 156 inputs, 0 undriven; ABC: SAT | vacuity/valid_check.txt |
| Reset base case, rules total/failing (vacuity 2) | tie 437/0, inv next state 18/0, FSM 6/0 | vacuity/stat_base.txt |
| Port canary (one gate swapped near s_rdata[0]) | checks 5736: SAT 1, UNSAT 5703, UNDEC 32; SAT by register: 1 s_rdata | results/stat_port.txt, results/canary.txt |
| FSM canary (first swappable cell behind u_fsm.state[4]) | checks 5736: SAT 80, UNSAT 5633, UNDEC 23 | results/stat_fsm.txt |
| Targeted FSM canary (cell in the D cone of u_fsm.state[4] that changes it in a legal state) | caught, candidate K=1: checks 5736: SAT 46, UNSAT 5658, UNDEC 32 | canary/stat_c1.txt |

Targeted FSM canary detail: nand2_2 to nor2_2 on _20785_, 10 cells back in the D cone of u_fsm.state[4]
(canary/fsm_canary_run.log). Six one-hot state checks fail, including u_fsm.state[4] itself; every SAT check is
listed in canary/sat_c1.tsv. The 32 UNDEC are the same multiplier and address checks as in the gate miter.

## Attempts (gate miter, per-check &sat; every failing check traced before the next attempt)
| Attempt | Result |
|---|---|
| 1 | result file not kept (attempt folder has no stat_gate.txt) |
| 2 | checks 5680: SAT 73, UNSAT 5575, UNDEC 32 |
| 3 | checks 5724: SAT 52, UNSAT 5642, UNDEC 30 |
| 4 | checks 5705: SAT 20, UNSAT 5662, UNDEC 23 |
| 5 | checks 5726: SAT 20, UNSAT 5680, UNDEC 26 |
| 6 | checks 5732: SAT 11, UNSAT 5694, UNDEC 27 |
| 7 | checks 5736: SAT 0, UNSAT 5704, UNDEC 32 |

Every SAT check in attempts 1 to 6 was traced to the cut, not to synthesis: misclassified hidden-name bits,
unreachable register values, or a wrong equal-bit partner. 0 synthesis differences were found.

## Assumptions and limits
- FSM states are legal one-hot codes; changes visible only in illegal codes are outside the claim.
- Both designs start from reset; the reset base case covers the first state.
- Yosys memory_map and the arithmetic passes wreduce, peepopt, alumacc and share are applied to the RTL as in
  synthesis and are trusted, not proven; gate-level simulation covers them functionally.
- RTL x values are free inputs (strict).
- The first FSM canary cell is logically invisible at the u_fsm.state flops (UNSAT with every assumption removed)
  and is caught at other registers.

## Files
scripts/ (all scripts as run, env14.sh with machine paths), rules/pairs.in, results/ (per-check status, logs gzipped,
inputs.sha256 of the miter, RTL json and netlist), undec/, vacuity/, canary/. MANIFEST.sha256 covers every file.
