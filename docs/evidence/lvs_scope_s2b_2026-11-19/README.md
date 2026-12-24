# LVS scope of s2b

The flow's LVS step, 23-netgen-lvs of p119_final_t1550_s2b, compares the Magic extraction of the final layout (21-magic-spiceextraction/mnist_cnn_top.spice) with the final Verilog netlist in Netgen, using sky130A_setup.tcl. The result is "Circuits match uniquely." with 24,471 devices and 24,320 nets on each side (netgen-lvs.log lines 4013 to 4018).

The run had MAGIC_EXT_USE_GDS = false, MAGIC_EXT_ABSTRACT = false and LVS_FLATTEN_CELLS = ["mnist_cnn_top"]. The extracted netlist lists each standard cell as an instance of its library subcircuit; lvs_canary_2026-10-02 shows one such line, instance X_34984_ of sky130_fd_sc_hd__and3_1. So the match covers which cell instances exist and how their pins connect through the routing. The transistors inside each cell are not compared.

LVS_INCLUDE_MARCO_NETLISTS is false, and Netgen reports that sky130_sram_1kbyte_1rw1r_8x1024_8 contains no devices on both sides, with a placeholder cell made for the Verilog module. The 11 SRAM instances are therefore compared on their pins and the nets on them only.

To show that this LVS fails when it should, lvs_canary_2026-10-02 moved one input pin to a new net in a copy of the extracted netlist and ran the same kind of Netgen script. Netgen reported "Netlists do not match." with 30,805 nets against 30,804 and named both nets. That canary was run on the earlier layout so_ef854d9_eco2, not on s2b.

Not covered here: a transistor-level LVS of the standard cells, which needs extraction from the GDS (MAGIC_EXT_USE_GDS = true); anything inside the SRAM macro; and a canary on the s2b netlist itself. lvs_transistor_s2b_2026-11-20 later extracted the GDS of this layout, compared the standard cells at transistor level (conb_1 and diode_2 by pins) and ran an open-net canary on the s2b netlist. The inside of the SRAM macro is still not compared.
