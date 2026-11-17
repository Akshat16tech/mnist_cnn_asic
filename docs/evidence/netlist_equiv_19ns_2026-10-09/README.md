# Synthesis netlist vs signed-off 19 ns netlist: equivalent (2026-10-09)

The 2026-10-03 method (docs/evidence/netlist_equiv_2026-10-03: cut_netlist.py and cec.sh, unchanged except three paths,
see scripts/run_cec.out) on the 19 ns design: synthesis netlist pnr/openlane/runs/p51_19ns/06-yosys-synthesis (the run the
post-route ECO started from) against the signed-off p63_19ns_eco final netlist (netlists.sha256).

- Both netlists keep the same 2,715 flop instances and 11 SRAM instances by name; every flop and SRAM is cut into
  inputs and outputs (gold_rep.txt, gate_rep.txt). Logic cells kept: 14,235 (synthesis) and 21,281 (final); the final
  netlist drops 125,983 decap, 30,654 fill, 27,337 tap and 566 diode instances (no outputs).
- Miter synthesis vs final: ABC UNSATISFIABLE in 0.01 s (abc_gate.log): equivalent. The extra cells of the final
  netlist (hold buffers, clock tree, resizer and ECO buffers) reduce to wires.
- Canary: a copy of the final netlist with one gate changed (canary.txt, _22269_ and2_1 to or2_1): SATISFIABLE
  (abc_canary.log): the check sees a one-gate difference.
- Run time 100 s. The cut netlists are not committed (not_committed_sha256.txt).
- Warning in both miters: "Async reset value \SET is not constant" (the asynchronous-set flops of the reset synchronizer).
