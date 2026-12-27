# Host speed and an early weight word, on the RTL

Two questions about the host, answered on the RTL with image 0 in Verilator (rtl tree 068e4c16). Both tests pass.

## Does a faster host shorten the run

| Weight writer | Clocks, start to done | LOAD | FC1 | FC1 waiting for weights | Digit |
|---|---|---|---|---|---|
| the one of test_real_mnist.py | 347,627 | 2,449 | 24,369 | 11,121 | 7, right |
| next word offered in the clock after the last one is taken | 347,627 | 2,449 | 24,369 | 11,121 | 7, right |

The faster host changes no count, so the wait in FC1 comes from the weight loader of the block and not from the test host. The first row repeats the counts of mac_efficiency_s2b_2026-11-20.

## A weight word after an image and before the next start

After image 0 the weight count stays at 14,344. A weight word offered then for 10,000 clocks is never accepted, on the address or on the data channel. After a reset the image runs again and gives the right digit. directed_hostx_s2b_2026-12-24 showed the same with the count forced to 14,344; here a real image set it.

Files: lane2_host.py is the test, run in tb/test_top with make MODULE=lane2_host and LANE_OUT set to the result file. host.json has the results and host_lines.txt the lines of the log.
