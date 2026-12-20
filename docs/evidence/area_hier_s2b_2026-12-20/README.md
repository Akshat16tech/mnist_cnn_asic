# Area by block, hierarchy kept

Yosys 0.65+57 (9d0cdb855) synth of the HEAD RTL with hierarchy kept, mapped to sky130_fd_sc_hd tt_025C_1v80 (area.ys, RTL hashes in inputs.sha256). bias_rom_d.v is bias_rom.v with BIAS_HEX_DIR set.
Total 149,208 um2 in 16,051 cells. Per module, without submodules: fsm_controller 50,079, conv_engine 33,167, mnist_cnn_top 10,747, mac_unit 8,967, fc_layer 4,472, axi_lite_slave 3,520, bias_rom 905, feature_buffer 851, weight_buffer 404, image_buffer 168, rst_sync 60 um2 (yosys.log).
The layout of record has 295,468 um2 of standard cells after placement, resizing and buffering (final/metrics.json). This run splits the logic by block; it does not replace that number.
