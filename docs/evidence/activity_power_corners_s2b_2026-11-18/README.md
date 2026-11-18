# Power at SS and FF, two more images, and leakage on s2b

The five VCD windows of activity_power_s2b_2026-11-18 were run through report_power again with the ss_100C_1v60 cell library and the max SPEF, and with ff_n40C_1v95 and the min SPEF. The SRAM keeps its TT library, the only one with power data (corners/pw_*.tcl, corners/pw_*.log, corners/summary.txt). energy_corners.py weights the windows by the same phase clock counts (corners/energy.txt).

| Corner | load | conv1 | pool1 | conv2 | fc1 | Energy uJ | Average mW |
|---|---|---|---|---|---|---|---|
| TT | 40.356 | 41.483 | 41.299 | 41.027 | 41.099 | 221.77 | 41.159 |
| SS | 37.714 | 38.641 | 38.507 | 38.271 | 38.330 | 206.79 | 38.378 |
| FF | 42.317 | 43.567 | 43.365 | 43.063 | 43.142 | 232.82 | 43.209 |

Window totals are in mW. Macro power is 26.862 mW at all three corners; clock power is 4.701 mW at SS, 5.771 mW at TT and 6.518 mW at FF.

images/run_img.sh simulates images 340 and 460 on the conv2 window with the same bench, using pixels from sdf_gls_cvc_images_2026-10-05/inputs. Image 340 gives digit 3 and image 460 digit 9, as recorded on 5 Oct, with x_reads=0, 0 timing violations, 69,527 polls and 5,485,831,000 ns, the same as image 0 (images/sim_*.txt, images/vcd_sha.txt). The testbench prints expected=7 for every image. conv2 power at nom_tt is 40.873 mW for image 340 and 40.910 mW for image 460 against 41.027 mW for image 0, at most 0.375% apart (images/pw_img*.log).

leaksum.py sums cell_leakage_power over the placed cells from each cell library (leakage/leak_*.txt): 0.2282 uW at TT, 158.27 uW at SS and 0.4522 uW at FF. decap_12, fill and tap cells and the SRAMs have no value. For the conv1 window report_power gives 0.2312 uW at TT and 159.3 uW at SS for the standard cells (leakage/conv1_groups.txt). The macro row adds 0.2094 mW at every corner although the SRAM liberty has no cell_leakage_power (sram_macro_notes_2026-11-17).
