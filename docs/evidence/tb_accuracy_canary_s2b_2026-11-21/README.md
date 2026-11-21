# Accuracy canary rerun on the RTL of record (2026-11-21)

Same question as tb_accuracy_canary_2026-10-03, which ran on older RTL: can the RTL accuracy test fail? canary.sh reruns its recipe unchanged on the RTL of record. select_fault.py chooses the same fault, fc2_w[2][28] 75 to -66, hex line 14117 4b to be; expected.txt is byte-identical to the 10-03 one and the canary hex has the same sha256 (hex.sha256). canary.out is empty (0 bytes): the commit and RTL lines canary.sh was meant to write there were not captured, so this folder does not record them.

Run: canary_wsel.py and test_real_mnist, 3 images, Verilator 5.048, cocotb 2.0.1, build and results outside the repo, under run_guarded. Result (run.log): the test fails with "RTL disagrees with the Python INT8 model on 1 image(s) (idx, label, py, rtl): [(1, 2, 2, 6)]", exactly the predicted list; TESTS=1 PASS=0 FAIL=1, 104.85 s of real time, tree clean afterwards.

The limit found on 10-03 still holds: the test compares only the final digit.
