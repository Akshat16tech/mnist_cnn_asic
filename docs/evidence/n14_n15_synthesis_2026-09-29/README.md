# N14 / N15: synthesis checks

- N14: 0 latches inferred (every "latch" line is PROC_DLATCH reporting none, the register named done_latch, or the latch techmap library); 0 multiple-driver or undriven messages; 0 Yosys warnings (n14_synthesis_triage.txt).
- N15: hierarchical synthesis without flattening (n15_hier.ys; plain synth + abc on the TT library, so totals differ from OpenLane's flow) gives cells and area per module (n15_hier_stat.txt). Every RTL module is present; 5 mac_unit instances (4 conv + 1 FC) at 8,981 um2 each.
- Area split (181,424 um2 total): fsm_controller 81,722 (45%), 5 x mac_unit 44,906 (25%), conv_engine without MACs 34,923 (19%), top glue 10,763, fc_layer 4,444, axi + ROM + buffers + rst_sync 4,665.
- Finding: the controller is larger than all 5 MACs together. Likely cause (not measured): 4 parallel requant_relu_clip datapaths, each a 64-bit sign-extended multiply by an 18-bit constant. Recorded as an area target after signoff.
