# Architecture, passed: weights in SRAM, 11 macros, lint clean

Entry:    DEC-02 (weight storage), DEC-04 (one conv engine), DEC-23 (five MAC units)
Run:      p119_final_t1550 (front end of the layout of record p119_final_t1550_s2b)
Tool:     Verilator 5.048 lint, Yosys synthesis (OpenLane 2.3.10)
Netlist:  synthesis netlist sha256 a0bf2e0802fbd65d

## Result

| item | value | source |
|---|---|---|
| SRAM macros (sky130_sram_1kbyte_1rw1r_8x1024_8) | 11 | stat.rpt |
| flip-flops | 2,753 (dfxtp 2,751, dfstp 2) | stat.rpt |
| RTL modules checked | 12: mnist_cnn_top, mac_unit, rst_sync, axi_lite_slave, fsm_controller, weight_buffer, bias_rom, image_buffer, feature_buffer, conv_engine (KERNEL=3), fc_layer, mac_array | pre_synth_chk.rpt |
| Yosys check problems | 0 | pre_synth_chk.rpt, chk.rpt |
| lint warnings | 0 | verilator-lint.log |

## What changed from failed 1

The weights left logic for SRAM (9 macros to 11). The routing result of this change is
shown in stages 04 and 08.

## Files

tool.png             RTL hierarchy, sequential cells and SRAM count, lint log
plot.svg             counts parsed from stat.rpt and pre_synth_chk.rpt
plot_architecture.png block diagram of record, docs/figures/01_architecture_rtl/01_fig_architecture_s2b.png

## Source

| file | taken from | sha256 |
|---|---|---|
| pre_synth_chk.rpt | pnr/openlane/runs/p119_final_t1550/06-yosys-synthesis/reports/pre_synth_chk.rpt | 6e8da756e275fdb8 |
| stat.rpt | pnr/openlane/runs/p119_final_t1550/06-yosys-synthesis/reports/stat.rpt | a1fca570f05adbdf |
| verilator-lint.log | pnr/openlane/runs/p119_final_t1550/01-verilator-lint/verilator-lint.log | 55f9471fc64dcd88 |
| mnist_cnn_top.nl.v (synthesis netlist) | pnr/openlane/runs/p119_final_t1550/06-yosys-synthesis/mnist_cnn_top.nl.v |  |
| 01_fig_architecture_s2b.png | repo at a1b6486: docs/figures/01_architecture_rtl/ | 60b3cdf1e48f70c7 |
