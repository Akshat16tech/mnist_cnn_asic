# Accuracy testbench canary: one weight byte, one wrong digit, test fails (2026-10-03)

Question: can the RTL accuracy test (tb/test_top/test_real_mnist.py, test_real_mnist_images)
fail? It passes when the RTL digit equals the Python INT8 golden digit for every image, so a
canary has to make the RTL compute something else while the golden model stays correct.

Why this works: the RTL gets its weights over AXI from weights/hex/weights_all.hex (the test's
module global WEIGHT_HEX); the golden model reads weights/*_weights_int8.npy. Changing a byte in
a copy of the hex file changes the RTL's arithmetic only. Biases are read by both sides from the
same bias hex files and are left alone.

Fault selection (select_fault.py, run from the repo root): the hex file equals conv1, conv2,
fc1 and fc2 weights of the .npy files in that order (checked), so its last 320 entries are
fc2_w in row-major order. For images 0 to 2 the golden fc1 outputs are fixed; every single-byte
value of every fc2 weight is tried, and the smallest change that flips exactly one image's digit
is chosen: fc2_w[2][28] 75 -> -66 (delta 141), hex line 14117 4b -> be (weights_all_canary.diff,
hex.sha256). Predicted: image 1 goes from 2 to 6; images 0 and 2 unchanged.

Run: canary_wsel.py has no tests; listed first in MODULE=canary_wsel,test_real_mnist, it points
WEIGHT_HEX at the canary copy before the unchanged test runs. N_IMAGES=3,
COCOTB_TEST_FILTER=test_real_mnist_images, Verilator build and results outside the repo
(SIM_BUILD, COCOTB_RESULTS_FILE); rtl/ and tb/ untouched (git status clean afterwards).

Result (run.log, results.xml): image 0 RTL 7, image 1 RTL 6, image 2 RTL 1; "RTL vs Python
INT8: 2/3 agree"; the test fails with "RTL disagrees with the Python INT8 model on 1 image(s)
(idx, label, py, rtl): [(1, 2, 2, 6)]", exactly the predicted list (expected.txt). TESTS=1
PASS=0 FAIL=1; make rc 2 because the test failed; 137 s including the build.

Limit found: the test compares only the final digit. A fault that moves logits without changing
the argmax passes. On images 0 to 2 the smallest single fc2 weight change that flips exactly one
digit is 141 of a possible 255. Layer-by-layer RTL traces exist only for images 0 and 460
(tb/test_top/*_rtl_full_img*.json).

Reproduce: python3 select_fault.py weights/hex/weights_all.hex <dir> 3 (writes the canary hex
and expected.txt; reproduces both byte for byte), then the run line above.
