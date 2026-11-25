# Glossary

| Term | Meaning here |
|---|---|
| AXI4-Lite | The host bus: separate write address (AW), write data (W), write response (B), read address (AR) and read data (R) channels, one transfer at a time |
| Corner | A process, temperature and voltage point. max_ss_100C_1v60 is slow process, 100 C, 1.60 V with maximum RC; min_ff_n40C_1v95 is fast process, -40 C, 1.95 V with minimum RC |
| Setup, hold | Setup: data must arrive before the capturing clock edge. Hold: it must not change too soon after. Slack is the margin; negative slack is a failure |
| WNS, TNS | Worst negative slack and total negative slack over all endpoints |
| OCV derate, CRPR | Derate scales cell and wire delays (here 0.95 early, 1.05 late) to cover on-chip variation. CRPR removes the derate on the clock path that launch and capture share |
| Clock uncertainty | Margin subtracted from every check for jitter and anything not modelled: 0.5 ns setup, 0.25 ns hold |
| vclk_host | A virtual clock in the SDC that stands for the host's copy of clk, delayed by the measured clock-tree insertion |
| CTS | Clock tree synthesis: the buffer tree from the clk pin to every flop and SRAM clock pin |
| Slew | Rise or fall time of a signal. The SRAM library's table stops at 0.04 ns; this design targets 0.077 ns |
| Hold-fix cell | A delay cell the flow inserts to make a hold check pass |
| ECO | Engineering change order: a small edit to a routed design without redoing place and route |
| DRC, LVS, XOR | Design rule check (layout geometry), layout versus schematic (layout matches netlist), and a geometric diff of two GDS stream-outs |
| Antenna | Charge collected on a long wire during manufacture that can damage a gate; fixed with diodes or layer changes |
| IR drop, EM | Voltage lost in the power grid; electromigration, wear of a wire from current density |
| SDF, GLS | Standard delay format, the routed delays; gate-level simulation of the netlist with those delays |
| Equivalence, miter, UNSAT | Proof that two netlists compute the same function. The miter is a circuit that outputs 1 when they differ; UNSAT means no input makes it 1 |
| Canary | A deliberate fault added to a copy, to show that a check can fail |
| INT8, requantizer | 8-bit integer weights and activations; the requantizer scales a 32-bit sum back to 8 bits: (acc x MULT) >>> 23, ReLU, clip to 127 |
| Golden model | model/full_golden_model.py, the Python model of the RTL's arithmetic that every simulation is compared against |
| DFT, scan, MBIST | Design for test; scan chains to load and read flop states; memory built-in self-test. None are in this version |
| IDs | D-nnn in DEBUG_JOURNAL.md; DEC, REF and LIM in DECISIONS.md; W-name in WAIVERS.md |
