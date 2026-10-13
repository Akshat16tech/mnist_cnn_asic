# Third-party content and tools

My own files in this repository (RTL, scripts, constraints, configuration, documents) are licensed under Apache-2.0, see LICENSE. The material below comes from others and keeps its own terms. Each licence was read from the source's own LICENSE file on 2026-10-13; where no file exists, the table says so.

## Content stored in this repository

| What | Where | Source | Licence |
|---|---|---|---|
| Behavioural Verilog model of the SRAM macro sky130_sram_1kbyte_1rw1r_8x1024_8 | rtl/sram_models/ | sky130_sram_macros (github.com/efabless/sky130_sram_macros, generated with OpenRAM), as installed by open_pdks 0fe599b2 | Apache-2.0 (LICENSE of that repository; the local PDK install has no licence file in libs.ref/sky130_sram_macros) |
| SRAM Liberty files derived from the vendor TT Liberty: SS and FF delay estimates and a trimmed copy | docs/evidence/sram_corner_est_sta_2026-10-06/lib, docs/evidence/sram_addr_slew_repair_lib_2026-10-06/lib | as above | Apache-2.0, as above; the estimates are my scaling of the vendor file, not characterized data |
| SRAM and PDK layout, LEF and SPICE extracts kept as root-cause evidence | docs/evidence/prboundary_rootcause_2026-10-02, sram_spice_probe_2026-10-02, sram_trim_read_2026-10-05, sram_spice_feasibility_2026-10-01 | sky130_sram_macros; SkyWater sky130 PDK (github.com/google/skywater-pdk) built by open_pdks (github.com/RTimothyEdwards/open_pdks) | Apache-2.0 (LICENSE of each of the three repositories) |
| MNIST label files and test images derived from the MNIST test set | model/data/MNIST/raw (label files only), model/mnist_test_samples.bin, image vectors under tb/ and docs/evidence | MNIST database (Y. LeCun, C. Cortes, C. J. C. Burges), downloaded with torchvision.datasets.MNIST | No licence file is distributed with the dataset and its page (yann.lecun.com/exdb/mnist) states no terms; these files are not relicensed by this repository |
| Trained weights | model/*.pth, weights/*.npy and the hex files built from them | my training on the MNIST training set | Apache-2.0 (mine); the training data terms are as in the row above |

## Built with (tools used, not distributed here)

OpenLane 2.3.10 (Apache-2.0, from its installed package metadata), OpenROAD ad808fd (BSD-3-Clause, LICENSE of github.com/The-OpenROAD-Project/OpenROAD), OpenRAM (BSD-3-Clause, LICENSE of github.com/VLSIDA/OpenRAM; it generated the SRAM macros), Yosys, Magic 8.3.489, KLayout 0.29.8, Netgen, Verilator, Icarus Verilog 11, CVC, cocotb 2.0.1, PyTorch and torchvision.
