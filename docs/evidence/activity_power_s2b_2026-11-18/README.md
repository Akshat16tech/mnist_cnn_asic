# Activity power and energy per inference on s2b

One MNIST image (pixels_0.hex, expected digit 7) was simulated on the s2b final netlist with OSS-CVC, the max_ss_100C_1v60 SDF and a 15.5 ns clock (sim/run_gls3.sh, sim/tb_gls.v). Register _29394_ is forced to 0 for the first 5 clocks (FV=0), as in the earlier SDF runs of this netlist. All five runs returned digit 7, MATCH, x_reads=0 and 0 timing violations (sim/result.csv, sim/sim_*.txt).

Each run dumps one VCD window, counted in clocks from the start write (sim/vw.vh). The VCDs are not committed; sim/vcd_sha.txt holds their sha256 prefix and size. sim/shift3.py moves a window to time 0 and drops the dumpoff block.

Power is OpenROAD report_power at nom_tt_025C_1v80 with the nom SPEF, the SDC of record, propagated clocks and read_vcd -scope mnist_cnn_top (power/pw_template.tcl, power/pw_*.log). Energy weights each window total by the clock count of the phases it stands for (power/energy2.py).

| Window | Start, length (clocks) | Phase clocks | Window share | Total mW | Macro | Sequential | Clock | Combinational | Energy uJ |
|---|---|---|---|---|---|---|---|---|---|
| load | +100, 1,800 | 2,449 | 73.50% | 40.356 | 26.862 | 7.111 | 5.771 | 0.612 | 1.532 |
| conv1 | +40,000, 2,000 | 95,992 | 2.08% | 41.483 | 26.862 | 7.167 | 5.771 | 1.684 | 61.722 |
| pool1 | +99,000, 2,000 | 7,020 (pool1 and pool2) | 28.49% | 41.299 | 26.862 | 7.090 | 5.771 | 1.576 | 4.494 |
| conv2 | +200,000, 2,000 | 217,316 | 0.92% | 41.027 | 26.862 | 7.148 | 5.771 | 1.247 | 138.196 |
| fc1 | +330,000, 5,000 | 24,850 (fc1, fc2, argmax) | 20.12% | 41.099 | 26.862 | 7.174 | 5.771 | 1.293 | 15.830 |

Start to done is 347,627 clocks, 5.3882 ms. Energy is 221.77 uJ per inference, average 41.159 mW. The vectorless total on the same inputs is 48.6888 mW (check/u.log).

## Scope

- One image, one SDF corner for the simulation, nom_tt for power. SS and FF power were not run.
- pool1 stands in for pool2, and fc1 for fc2 and argmax.
- Macro power is 26.862 mW in every window because the SRAM liberty charges internal power on every clock edge whatever the chip select (sram_macro_notes_2026-11-17).
- Glitch activity is what the SDF simulation produces.

## Annotation checks (check/)

- In the conv1 window, 22,513 of 24,271 output pins get their activity from the VCD; 415 are clock, 88 constant and 1,255 unknown. The CVC and Icarus VCDs give the same output counts (o_cvc.log, o_icarus.log, origin.tcl).
- The 1,255 unknown outputs are 176 SRAM dout pins, whose VCD scope is renamed (u_feat_buf_g_sram_0__u_sram for u_feat_buf.g_sram[0].u_sram), and 1,079 outputs of buffers, delay cells and flops (u.log). In the conv1 VCD 1,852 output pins hold X for the whole window (x_conv1.txt); a pin that stays X makes no transitions. The match between the two sets was not checked pin by pin.
- Between 22 and 424 output pins per window pass through X while toggling (x_*.txt). Removing the X changes from the conv2 VCD (xclean.py) moves its total from 41.027 to 40.992 mW (pw_conv2_xclean.log).
- 88 SRAM dout nets carry load, 0.509 pF in all. At one transition per clock they add at most 0.0532 mW, 0.287 uJ per inference (dout.txt, dout_cap.py). The other 88 are dout0 no-connects (unmatched.txt).
- In this OpenROAD build set_power_activity -global replaces the VCD activity on every pin: both VCDs give 39.674 mW at -activity 0.0 and 74.913 mW at 0.5 (global_*.log). set_power_activity -pins changed nothing (u.log).
