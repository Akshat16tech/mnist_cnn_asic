# Directed tests, set 2, 8 tests (s2b RTL)

`tb/test_top/test_directed2.py`, one cocotb test per run on Verilator with ADDR_SHADOW on. The
runner stops the list unless the run prints a TESTS line with FAIL=0 and its log holds 0
`SHADOW MISMATCH` lines.

Result (`results.txt`): 8 of 8 runs rc 0, TESTS=1 PASS=1 FAIL=0, 0 SHADOW MISMATCH lines each.

DIRECTED lines (`excerpts/`, one file per test; clocks as counted by the test, 347,632 for a
normal image):

- short_stream: 3,000 weight words accepted, w_loaded 12,000, not finished, FSM state 6 after
  695,256 clocks. After reset: 3,586 accepted, w_loaded 14,344, digit 2.
- long_stream: accepted stays 3,586, w_loaded 14,344, digit 7.
- stuck_host: 547,628 clocks (199,996 more than a normal image), digit 7.
- writes_during_inference: pixel writes during inference, 347,636 clocks, digit 7, equal to
  the digit of the unmodified image.
- saturation: all pixels 255 gives 6, all 0 gives 1; golden 6 and 1.
- boundary_pixels: digit 8, golden 8.
- small_margin: images 62, 259, 211 (margins 1,009, 1,518, 1,750) give 9, 6, 5, equal to golden.
- reset_during_load: reset after 200 of 784 pixel writes, then a full run: 3,586 accepted, digit 2.

Every run ends in state 9 with w_loaded 14,344 except the first short_stream phase.
