# Architecture, RTL and RTL checks

The block takes one 28 x 28 image over AXI4-Lite, runs a seven-layer INT8 network and returns one digit. On the 10,000 MNIST test images the RTL gives the same digit as the bit-exact Python model every time ([rtl_regression_10k_s2b_2026-11-24](../evidence/rtl_regression_10k_s2b_2026-11-24)). An image takes 347,627 clocks from start to done, 5.3882 ms at 15.5 ns ([fsm_phase_clocks_s2b_2026-11-21](../evidence/fsm_phase_clocks_s2b_2026-11-21), [RESULTS.md](../RESULTS.md)).

![Host interface, controller, datapath and the 11 SRAMs](../figures/01_architecture_rtl/01_fig_architecture_s2b.png)

The image comes in as 784 bytes and stays in one SRAM. The 14,344 weight bytes come in for each image and pass through the 2,048-byte window.

## The shape of the design

Five MAC units do all the arithmetic, four in the convolution engine and one in the fully connected layer. Every layer writes its output to one of two feature banks and reads its input from the other. The 14,344 weight bytes do not stay on the chip: the host streams them for each image through a 2,048-byte window in two SRAMs, 3,586 words in all. The start command, the window and the register map are in [ARCHITECTURE.md](../ARCHITECTURE.md) and [HOST_INTERFACE.md](../HOST_INTERFACE.md).

One requantizer serves all layers. It multiplies the layer result by a fixed constant and clips it to 0 to 127, and this multiply is the path that limits the clock ([08_timing.md](08_timing.md)).

![Controller states, with the condition on each transition and the clocks spent in each](../figures/01_architecture_rtl/03_fig_fsm_s2b.png)

The two convolutions take 90.1 % of the clocks. Most of that is weight fetch: a channel pass spends 39 clocks loading 36 weights through one byte-wide port and 9 clocks multiplying ([mac_efficiency_s2b_2026-11-20](../evidence/mac_efficiency_s2b_2026-11-20), [ARCHITECTURE.md](../ARCHITECTURE.md)). A dataflow that keeps weights in place needs an RTL change and is on the list for the next revision ([REDESIGN.md](../REDESIGN.md)).

## The AXI bug

The first slave needed address and data in the same clock to complete a write. AXI lets them come apart, and the port would then hang. The testbenches had always driven both together, so every test passed. Four new tests that split the channels fail on that slave and pass on its replacement, which has a holding register for each write channel (commit d06d506, DEC-13 in [DECISIONS.md](../DECISIONS.md)). The protocol monitor now passes on the slave of record and fails 3 of its 4 tests on the slave of the 19 ns layout ([axi_monitor_19ns_tag_2026-11-23](../evidence/axi_monitor_19ns_tag_2026-11-23)).

A formal proof covers the handshake rules of the new slave: 15 assertions, by k-induction to depth 20, with a reset allowed at any time. Three one-line mutants of the RTL each make it fail ([axi_formal_2026-11-21](../evidence/axi_formal_2026-11-21)).

## Checks that were shown to fail

A check that has never failed proves little, so most of them have a planted fault.

| Check | Clean result | With a planted fault |
|---|---|---|
| Lint, Verilator | 0 messages | 1 unused wire is reported ([lint_canary_rtl_2026-12-25](../evidence/lint_canary_rtl_2026-12-25)) |
| Assertions on state, weight count and clip range | hold over an inference | each canary fires with its own message ([assertions_s2b_2026-11-22](../evidence/assertions_s2b_2026-11-22)) |
| Shadow checkers that recompute addresses and requantized values | 0 mismatches | 9 of 9 forced faults are caught ([shadow_fault_injection_s2b_2026-11-22](../evidence/shadow_fault_injection_s2b_2026-11-22)) |
| Assertions on the reset synchronizer | pass, also with a reset during a run | 4 of 4 planted errors are caught ([reset_assertions_rtl_2026-12-25](../evidence/reset_assertions_rtl_2026-12-25)) |

One of the forced faults still gave the right digit, which is why the digit alone is not the pass rule.

Code coverage on 5 images is 113 of 125 lines, 8,120 of 9,412 toggles, 247 of 252 branches and 85 of 90 expressions. The 29 lines hit fewer than 10 times are listed with a reason each; 11 of them are default branches that no state value can select ([coverage_s2b_2026-11-22](../evidence/coverage_s2b_2026-11-22)). The RTL carries 24 lint exceptions; with them removed the same lint gives 25 warnings ([VERIFICATION.md](../VERIFICATION.md), row lint pragmas).

## What the host must not do

- A start written while the block is busy hangs the run: no done within 700,000 clocks. A reset recovers it, and the next image is right ([directed_tests_s2b_2026-11-21](../evidence/directed_tests_s2b_2026-11-21)).
- A weight stream that stops short leaves the block waiting. With 3,000 of the 3,586 words it was still busy after 695,256 clocks, and a reset recovers it ([directed_tests2_s2b_2026-11-23](../evidence/directed_tests2_s2b_2026-11-23)).
- Every write acts on all 32 bits, and the response is always OKAY, so the host gets no error for a bad address.

These rules are documented and not guarded in hardware, because the RTL of the layout is fixed. Guards cost an RTL change with a new layout and are item 7 of the next revision ([REDESIGN.md](../REDESIGN.md)).
