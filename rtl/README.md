# rtl

The design. docs/ARCHITECTURE.md describes the blocks and how data moves between them.

| File | Module |
|---|---|
| top/mnist_cnn_top.v | Top level: block wiring, pooling, weight-window loader, bias pre-load, buffer muxes |
| axi/axi_lite_slave.v | AXI4-Lite register interface |
| control/fsm_controller.v | Layer sequencing, conv and pooling addresses, the shared requantizer |
| control/rst_sync.v | Reset synchronizer |
| conv/conv_engine.v | 3x3 convolution, 4 filters in parallel, both conv layers |
| fc/fc_layer.v | Fully connected layer, one neuron per start |
| mac/mac_array.v, mac/mac_unit.v | Pipelined INT8 MACs |
| memory/image_buffer.v, feature_buffer.v, weight_buffer.v | SRAM wrappers |
| memory/bias_rom.v | The 66 biases, read from weights/hex at build time |
| sram_models/sky130_sram_1kbyte_1rw1r_8x1024_8.v | Simulation model of the vendor SRAM |

CI lints the design files on every push; the result must be 0 errors.
