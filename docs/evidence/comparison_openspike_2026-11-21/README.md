# One comparison point: OpenSpike

OpenSpike (F. Modaresi, M. Guthaus and J. K. Eshraghian, arXiv 2302.01015, a preprint that names no venue) is an open-source spiking neural network accelerator in sky130 with OpenRAM SRAM macros, hardened with OpenLane and taped out. Its figures below are taken from that paper. The s2b figures are from docs/RESULTS.md and the evidence folders it names.

| | OpenSpike | s2b |
|---|---|---|
| Network | 1024-1024-10 dense SNN | INT8 CNN: 2 conv, 2 pool, 2 FC |
| Weights | 1,059,840 | 14,344 |
| SRAM | about 154 kB of dual-port 2 kB macros, 21.89 mm2 | 11 macros of 1 KB, sky130_sram_1kbyte_1rw1r_8x1024_8 |
| Die area | 33.3 mm2 | 4.2902 mm2 (2084.08 x 2058.56 um) |
| Clock | 40 MHz on the SRAMs, 20 MHz core | 64.5 MHz (15.5 ns) |
| MNIST accuracy | 99.12 % | 99.03 % (INT8 model; RTL equal to it on 500 images) |
| Time per image | 20.72 us | 5.3882 ms |
| Images per second | 48,262 | 185.6 |
| Power | 119 mW worst case | 41.159 mW average at nom_tt |
| Energy per image | not reported | 221.77 uJ at nom_tt |
| Silicon | taped out | not taped out |

The s2b area and images per second are computed here from the die size and the time per image. From the paper's 119 mW and 20.72 us, OpenSpike's energy per image would be at most 2.47 uJ; the paper does not report that figure.

Not compared: power at a common corner and activity, the host transfer time before each image, and the area of the logic without the macros.

Source: https://arxiv.org/abs/2302.01015
