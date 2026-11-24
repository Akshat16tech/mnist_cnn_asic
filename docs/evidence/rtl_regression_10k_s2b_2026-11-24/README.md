# RTL regression on images 500 to 9,999 in two shards (s2b RTL)

Continues rtl_regression_sharded_2026-11-20 (images 0 to 499) with the same test (test_gls_list
in tb/test_top, Verilator 5.048, cocotb 2.0.1) and the same simulation binary, sim_build/Vtop,
which make did not rebuild because no RTL file is newer (`vtop.txt`). `scripts/v12k_n.sh`
started two shards (images 500 to 5,249 and 5,250 to 9,999). Both stopped after the power
watcher's battery warning, at 2,864 and 2,879 rows (`run/`), and `scripts/v12k_resume.sh`
restarted them on the same lists. test_gls_list skips indices already in its CSV, so no image
ran twice.

Result (`summary.txt`): 9,500 rows, 9,500 distinct images, 500 to 9,999. The RTL digit equals
the INT8 model on 9,500 of 9,500 and the label on 9,406.

With the 500 of rtl_regression_sharded_2026-11-20: 10,000 of 10,000 distinct images, RTL equal
to the INT8 model on 10,000 and to the label on 9,903 (99.03 %).
