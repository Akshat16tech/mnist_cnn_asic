# Random power-up state, Verilator --x-initial unique (s2b RTL)

Build `--x-initial unique`, run `+verilator+rand+reset+2 +verilator+seed+N`: every variable,
the SRAM model contents included, starts at a random value. `scripts/` holds the four runners.

Shadow checkers off (SHADOW=0, test_real_mnist, 7 tests): seed 1 on 1 image and seeds 2 to 5 on
20 images each, every seed TESTS=7 PASS=6 FAIL=0 SKIP=1; on seeds 2 to 5 the RTL agrees with the
Python INT8 model on 20 of 20 images (`excerpts/shadow_off.txt`).

Shadow checkers on (`tb/test_top/test_random_init.py`, ADDR_SHADOW): power-on reset with rst low
at 0 ns and high at 1 ns, clock starting low, first rising edge at 5 ns. Seed 1: 20 of 20 images
agree, 0 SHADOW MISMATCH lines. Seed 2 stops at t=0: the write-collision, ctrl base and requant
pipe checkers fire before the testbench has driven any signal (`excerpts/shadow_on.txt`).

The checkers sample on posedge clk, gated by reset (fsm_controller, conv_engine) or not gated
(write collision, mnist_cnn_top). Two earlier tries (`excerpts/reset_timing_tries.txt`): with the
clock starting high, its first edge came at t=0 before reset was driven; with rst driven high at
t=0, rst_sync saw no rising edge on rst_async and rst_synced kept its random value at the first
edge (t=5000, 5 ns). The seed 2 failure at t=0 points at a clock edge from the random initial
value of clk (inferred, not confirmed).
