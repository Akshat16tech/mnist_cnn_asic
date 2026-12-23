# Glossary

| Term | Meaning here |
|---|---|
| AXI4-Lite | The host bus: separate write address (AW), write data (W), write response (B), read address (AR) and read data (R) channels, one transfer at a time |
| Corner | A process, temperature and voltage point. max_ss_100C_1v60 is slow process, 100 C, 1.60 V with maximum RC; min_ff_n40C_1v95 is fast process, -40 C, 1.95 V with minimum RC |
| OCV derate, CRPR | Derate scales cell and wire delays (here 0.95 early, 1.05 late) to cover on-chip variation. CRPR removes the derate on the clock path that launch and capture share |
| Clock uncertainty | Margin subtracted from every check for jitter and anything not modelled: 0.5 ns setup, 0.25 ns hold |
| vclk_host | A virtual clock in the SDC that stands for the host's copy of clk, delayed by the measured clock-tree insertion |
| Slew | Rise or fall time of a signal. The SRAM library's table stops at 0.04 ns; this design targets 0.077 ns |
| Equivalence, miter, UNSAT | Proof that two netlists compute the same function. The miter is a circuit that outputs 1 when they differ; UNSAT means no input makes it 1 |
| Canary | A deliberate fault added to a copy, to show that a check can fail |
| INT8, requantizer | 8-bit integer weights and activations; the requantizer scales a 32-bit sum back to 8 bits: (acc x MULT) >>> 23, ReLU, clip to 127 |
| Golden model | model/full_golden_model.py, the Python model of the RTL's arithmetic that every simulation is compared against |

## ID prefixes

| Prefix | Meaning | Where |
|---|---|---|
| DEC | design decision | docs/DECISIONS.md |
| REF | retracted claim, with its correction | docs/DECISIONS.md |
| LIM | known limit | docs/DECISIONS.md |
| D | dated debug entry | docs/journal/DEBUG_JOURNAL.md |
| W- | signoff waiver | docs/WAIVERS.md |
| BUG- | RTL bug, since fixed | rtl/top/mnist_cnn_top.v, docs/journal/DEBUG_JOURNAL.md |
| S | figure of the s2b layout | docs/figures/FIGURES.md |
| C, L | figure of the 19 ns layout | docs/history/figures_19ns/FIGURES.md; L3 is in docs/figures/FIGURES.md |
