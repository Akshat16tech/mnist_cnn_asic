# tb

cocotb testbenches. docs/VERIFICATION.md lists what every test asserts and the last results.

| Folder | Checks |
|---|---|
| test_mac, test_mac_unit | The MAC unit: latency, accumulation, clear, signs, a hand-checkable 2-tap trace |
| test_axi | The AXI4-Lite slave, including the split-channel cases |
| test_weight_buffer | Same-cycle read and write in the weight SRAMs |
| test_conv, test_fc | The two engines against the real SRAM buffers |
| test_pool | Pooling inside the full design |
| test_top | The full design on MNIST images against the golden model; Makefile.gls runs the same tests on a netlist |
| test_scoreboard | Every feature-buffer write and the FC1 and FC2 results against the golden model |
| test_assert | The assertions in assertions.sv, bound to the RTL |
| test_rtlx | The RTL in Icarus with 4-state values, to look for X (run_x.sh) |
| formal/axi | The SymbiYosys proof of the AXI4-Lite slave (axi_fv.sby) |
| test_hostx | Weight words sent before the first start and with w_loaded forced to its value after an image, in Icarus (tb_hostx.v; the command is in docs/evidence/directed_hostx_s2b_2026-12-24/compile.log) |
| gls | The routed netlist with SDF delays in OSS-CVC, one image per run (run_one.sh) |

Run `make` in a folder; test_rtlx, test_hostx, formal/axi and gls run from the file named in their row. hex_paths.mk gives the weight and bias paths and must be included
by every Makefile that compiles bias_rom.v.
