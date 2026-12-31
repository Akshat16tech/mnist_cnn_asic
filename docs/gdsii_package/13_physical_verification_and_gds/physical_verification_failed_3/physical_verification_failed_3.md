# Physical verification and GDS, failed 3: the final netlist is equivalent to the synthesis netlist; EQY could not partition it, 2026-10-03

Entry:    final netlist equals synthesis netlist (docs/journal/DEBUG_JOURNAL.md), classed minor failure / method error
Date:     2026-10-03
Record:   docs/journal/DEBUG_JOURNAL.md, entry D-054, quoted below (other entries named in [brackets])
Final:    physical_verification_passed

## Result
Symptom: none expected, but no check had shown that placement, CTS, routing and the two hand-scripted ECO passes left the logic unchanged.

## Cause
EQY was tried first, with the synthesis netlist as gold and the signed-off final netlist as gate, and failed five times at partitioning on conflicting name matches: names inside the flattened cell models, then nets split by buffers the resizer inserted (fb_wr_addr[0] and net6454, the same signal that stopped the earlier RTL attempt in [RTL-to-netlist equivalence: partial by EQY, proved by a register cut]). EQY pairs nets by name, and place and route splits and renames nets.

## Change
Method changed to combinational equivalence with registers matched by instance name: both netlists keep the same 2,583 flops and 11 SRAMs, so each is cut at those pins into pure logic with identical ports, and ABC proves the Yosys miter. Two bugs in the cutter were found and fixed on the way: generated assigns ended in an escaped name that swallowed the semicolon, and SRAM read ports left open in one netlist and tied to no-connect nets in the other gave different port lists. Result: equivalent (ABC UNSATISFIABLE, 0.01 s, 0 AND nodes after structural hashing), comparing every flop D and clock pin, the SET_B pins, every SRAM input and the block outputs; a canary with one gate changed is found (SATISFIABLE, 0.07 s).

## Full entry from the record

Symptom: none expected, but no check had shown that placement, CTS, routing and the two hand-scripted ECO passes left the logic unchanged. EQY was tried first, with the synthesis netlist as gold and the signed-off final netlist as gate, and failed five times at partitioning on conflicting name matches: names inside the flattened cell models, then nets split by buffers the resizer inserted (fb_wr_addr[0] and net6454, the same signal that stopped the earlier RTL attempt in [RTL-to-netlist equivalence: partial by EQY, proved by a register cut]). EQY pairs nets by name, and place and route splits and renames nets. Method changed to combinational equivalence with registers matched by instance name: both netlists keep the same 2,583 flops and 11 SRAMs, so each is cut at those pins into pure logic with identical ports, and ABC proves the Yosys miter. Two bugs in the cutter were found and fixed on the way: generated assigns ended in an escaped name that swallowed the semicolon, and SRAM read ports left open in one netlist and tied to no-connect nets in the other gave different port lists. Result: equivalent (ABC UNSATISFIABLE, 0.01 s, 0 AND nodes after structural hashing), comparing every flop D and clock pin, the SET_B pins, every SRAM input and the block outputs; a canary with one gate changed is found (SATISFIABLE, 0.07 s). Also found: the synthesis netlist of the signed-off run is 027c3a48, not cb9a875a, the netlist the partial RTL-to-netlist EQY of [RTL-to-netlist equivalence: partial by EQY, proved by a register cut] used. Evidence: docs/evidence/netlist_equiv_2026-10-03.

## Files

tool.png   real lines from the evidence files the entry cites, with line numbers
plot.svg   not drawn: the record gives no before and after pair to plot

## Source

| file | taken from | sha256 |
|---|---|---|
| record entry text | repo at 3a3fd70: docs/journal/DEBUG_JOURNAL.md | bbd1d4ce2b41395d |
| README.md | repo at 3a3fd70: docs/evidence/netlist_equiv_2026-10-03/README.md | f855d1f71c6c4ffa |
| abc_canary.log | repo at 3a3fd70: docs/evidence/netlist_equiv_2026-10-03/abc_canary.log | fabfffc89d458b3b |
| abc_gate.log | repo at 3a3fd70: docs/evidence/netlist_equiv_2026-10-03/abc_gate.log | d017f6205810a96f |
| canary.txt | repo at 3a3fd70: docs/evidence/netlist_equiv_2026-10-03/canary.txt | 11f81c5d022725b3 |
| canary_rep.txt | repo at 3a3fd70: docs/evidence/netlist_equiv_2026-10-03/canary_rep.txt | 1f4c3ea359c8c9dd |
| cec.log | repo at 3a3fd70: docs/evidence/netlist_equiv_2026-10-03/cec.log | fa233252c3f646b0 |
| gate_rep.txt | repo at 3a3fd70: docs/evidence/netlist_equiv_2026-10-03/gate_rep.txt | bc56534392a82fdc |
| gold_rep.txt | repo at 3a3fd70: docs/evidence/netlist_equiv_2026-10-03/gold_rep.txt | 7422751a880fa413 |
