# Shadow checkers in the regression (s2b RTL)

`tb/test_top/Makefile` now builds with `ADDR_SHADOW` unless `SHADOW=0`, so the RTL shadow
checkers run in the cocotb regression under Verilator. `scripts/ci/run_unit_tests.sh` fails a
folder when its log has any `SHADOW MISMATCH` line, next to its make and `FAIL=` checks.

| Run | Result |
|---|---|
| image 0, shadows on (`normal.out`, `normal_make.log`) | ok, TESTS=1 PASS=1 FAIL=0, 0 SHADOW lines, digit 7 = label = model |
| image 0, `SHADOW_CANARY=1` (`canary3.out`, `canary3_make.log`) | FAIL: 38 SHADOW MISMATCH lines, rc 1 |

The canary builds with `tb/test_top/shadow_canary.vlt`, which marks `w_full_r` forceable. When
`w_full_r` next rises after reset (103,800 ns, `w_loaded` 2048), the test forces it to 0 for
100 clocks; the w_block checker reports each cycle the old and new blocking logic disagree.
The same fault under the 4-state simulator gave 39 lines (shadow_fault_injection_s2b_2026-11-22).
