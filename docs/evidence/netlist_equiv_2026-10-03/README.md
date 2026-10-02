# Synthesis netlist vs signed-off final netlist: equivalent, 2026-10-03

Combinational equivalence of the synthesis netlist (sha256 027c3a48...) and the signed-off final netlist after placement, CTS, routing and both ECO passes (sha256 ee64e1bf...), with registers matched by instance name (netlists.sha256).

## Method

cut_netlist.py rewrites each netlist as pure logic. Every flop is cut: its Q becomes an input, and its D, CLK and SET_B become outputs, all named after the flop instance. Every SRAM is cut the same way: data outputs become inputs and every connected input pin becomes an output. Diode, fill, decap and tap cells have no outputs and are removed. Yosys builds a miter of the two cut netlists with the PDK cell models (cec.sh), and ABC (strash, iprove) proves its output can never be 1.

Both netlists keep the same 2,583 flop instances and 11 SRAM instances by name (checked in cec.sh), and each cut netlist gets 7,872 ports. The comparison covers the D input of all 2,583 flops, the clock pin of all 2,583 flops, the 2 SET_B pins, 99 SRAM input ports and the block outputs. Comparing the clock pins shows that the clock tree delivers clk to every flop.

| | Synthesis netlist | Final netlist |
|---|---|---|
| Flops cut | 2,583 | 2,583 |
| SRAMs cut | 11 | 11 |
| Logic cells kept | 20,335 | 27,952 |
| Removed (no outputs) | none | 124,305 decap, 31,801 fill, 27,531 tap, 547 diodes |
| SRAM dout0 pins | 11 open | 11 tied to no-connect nets |

## Result

| Miter | ABC graph after strash | Verdict | Time |
|---|---|---|---|
| synthesis vs final | 2,806 inputs, 1 output, 0 AND nodes | UNSATISFIABLE: equivalent | 0.01 s |
| synthesis vs canary | 2,806 inputs, 1 output, 17,980 AND nodes | SATISFIABLE: the difference is found | 0.07 s |

The canary is a copy of the final netlist with one gate changed, instance _29920_ from and2_1 to or2_1 (canary.txt). The run took 67 s.

The final-netlist miter reduces to 0 AND nodes because ABC's structural hashing merges every final-netlist node with its synthesis twin once buffers, delay cells and clock buffers become wires and resized cells become the same logic: the miter output is the constant 0. The miter itself is not small: Yosys wrote 86,794 logic nodes (miter_gate.blif.gz). The canary run shows the same pipeline finds a single changed gate.

## Why not EQY

eqy_attempts/ holds five EQY configurations on the same pair. Each failed at partitioning with a conflicting name match (partition_errors.txt): first on names inside the flattened cell models, then, once those were hidden, on nets split in two by buffers the resizer inserted (fb_wr_addr[0] and net6454). EQY pairs nets by name, and place and route splits and renames nets, so the method here matches only at register and SRAM pins.

## Not covered

Timing. The SRAM internals (black boxes; their pin connections are compared). Cells with no outputs (removed). Register correspondence is by instance name; a register merged or duplicated in place and route would show up as different instance names, and none did.

## Reproduce

bash cec.sh with GOLD, GATE and the formal cell models from eqy.formal_pdk_proc (sky130_fd_sc_hd, PDK 0fe599b2).
