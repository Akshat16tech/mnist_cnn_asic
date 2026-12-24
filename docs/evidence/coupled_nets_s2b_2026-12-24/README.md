# Largest coupling neighbours of 12 nets

coupled_nets.py read the max SPEF of p119_final_t1550_s2b (sha256 fb02344a16aedc6eb9a55f4bdd63ccf3ba3df0d58951d217c0bcfd1ef9e2443b) and summed the coupling capacitance between each net and its neighbours. result.tsv lists the five largest neighbours of each net.

The 12 nets were picked by hand: eight long signal nets, one SRAM data input net (net3101) and three clock nets. The list is not a search for the worst nets. A SPEF does not give the layer or the spacing of a neighbour.

Command, from the repo root: python3 docs/evidence/coupled_nets_s2b_2026-12-24/coupled_nets.py pnr/openlane/runs/p119_final_t1550_s2b/final/spef/max/mnist_cnn_top.max.spef net5704 net5728 net5703 net5730 net1187 net5731 net5732 net1182 net3101 clknet_3_7_0_clk clknet_4_15_0_clk clknet_5_21__leaf_clk
