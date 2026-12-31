# Synthesis and constraints, failed 4: RTL equals the synthesis netlist by register cut; seven attempts, 0 synthesis differences, 2026-10-05

Entry:    RTL equals synthesis netlist by register cut (docs/journal/DEBUG_JOURNAL.md), classed major failure
Date:     2026-10-05
Record:   docs/journal/DEBUG_JOURNAL.md, entry D-057, quoted below (other entries named in [brackets])
Final:    synthesis_passed

## Result
Question: is the synthesis netlist (027c3a48, the input to place and route) equivalent to the RTL? A whole-design sequential check did not finish (UNDECIDED after about 1,790 s on both the canary and the real netlist), and the earlier EQY run was partial and on a different netlist ([RTL-to-netlist equivalence: partial by EQY, proved by a register cut]).

## Cause
What failed first, and why: in attempt 1, RTL bits with only hidden names were classified dead and left free, so the weight-register checks failed. Attempts 2 to 6 failed on states the design never reaches: synthesis had removed registers whose value equals another register or a constant, and the cut let the two disagree.

## Change
Method: both designs are cut at every flop and SRAM and compared with one Yosys miter and ABC, one check per netlist flop D and clock pin, SRAM input port and block output (5,736 checks). Each such bit was tied to its partner or constant, and invariants on reachable values were added (filter counter steps of 4; the four filter bases, latched conv bases and bias addresses written together). Every tie and invariant is assumed now and checked one cycle later, and checked again in the first state after reset with nothing assumed. Result (attempt 7): 0 failing checks; the whole miter UNSAT by ABC iprove in 296.70 s; the 32 checks the first pass left undecided also proved one by one; the assumptions are satisfiable; all 437 ties, 18 invariants and 6 FSM rules hold in the reset base case.

## Full entry from the record

Question: is the synthesis netlist (027c3a48, the input to place and route) equivalent to the RTL? A whole-design sequential check did not finish (UNDECIDED after about 1,790 s on both the canary and the real netlist), and the earlier EQY run was partial and on a different netlist ([RTL-to-netlist equivalence: partial by EQY, proved by a register cut]).

Method: both designs are cut at every flop and SRAM and compared with one Yosys miter and ABC, one check per netlist flop D and clock pin, SRAM input port and block output (5,736 checks). Flops are matched by name, by the one-hot FSM re-encoding read from the synthesis log, by explicit pairs, or by D-cone. RTL arithmetic goes through the same passes synthesis ran before mapping.

What failed first, and why: in attempt 1, RTL bits with only hidden names were classified dead and left free, so the weight-register checks failed. Attempts 2 to 6 failed on states the design never reaches: synthesis had removed registers whose value equals another register or a constant, and the cut let the two disagree. Each such bit was tied to its partner or constant, and invariants on reachable values were added (filter counter steps of 4; the four filter bases, latched conv bases and bias addresses written together). Every tie and invariant is assumed now and checked one cycle later, and checked again in the first state after reset with nothing assumed. In attempt 6 the last 11 failures read exactly the same register bits on both sides; the counterexamples were unreachable value combinations, not logic differences.

Result (attempt 7): 0 failing checks; the whole miter UNSAT by ABC iprove in 296.70 s; the 32 checks the first pass left undecided also proved one by one; the assumptions are satisfiable; all 437 ties, 18 invariants and 6 FSM rules hold in the reset base case. A port canary is caught at s_rdata only. The first FSM canary cell turned out to be logically invisible at the state flops; a targeted one (nand2 to nor2 on _20785_) fails six one-hot state checks including u_fsm.state[4]. Evidence: docs/evidence/rtl_netlist_equiv_2026-10-05. Limits: illegal FSM codes are outside the claim; memory_map and the arithmetic passes are trusted, not proven.

## Files

tool.png   real lines from the evidence files the entry cites, with line numbers
plot.svg   not drawn: the record gives no before and after pair to plot

## Source

| file | taken from | sha256 |
|---|---|---|
| record entry text | repo at 3a3fd70: docs/journal/DEBUG_JOURNAL.md | bbd1d4ce2b41395d |
| README.md | repo at 3a3fd70: docs/evidence/rtl_netlist_equiv_2026-10-05/README.md | fe18707b94e274dd |
