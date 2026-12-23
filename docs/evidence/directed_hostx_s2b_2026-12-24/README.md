# Weight words sent at the wrong time

tb/test_hostx/tb_hostx.v drives the RTL with four AXI writes in Icarus Verilog version 11.0, at 15.5 ns.

| Case | Result |
|---|---|
| T1, weight word after reset and before any start | accepted in 4 clocks, w_loaded goes to 4 |
| T2, weight word with w_loaded at 14,344, its value after an image | not accepted in 10,000 clocks |
| T3, start after T2 | accepted, w_loaded goes to 0 and busy to 1, so the word of T1 is lost |
| T4, weight word after that start | accepted in 4 clocks, w_loaded goes to 4 |

The bench sets w_loaded to 14,344 with a force and releases it; it does not run an image first. It also drops the T2 write after 10,000 clocks, which an AXI master must not do. A host that keeps the write valid stays stalled until rst.

The SHADOW MISMATCH line in the log comes from the force. w_full_r is one clock behind w_loaded, and the forced jump skips the early compare that hides this in normal use.

tb_hostx.log is the output, compile.log has the command, and inputs.sha256 lists the sources.
