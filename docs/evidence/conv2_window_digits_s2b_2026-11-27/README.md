# Conv2-window power of seven MNIST digits on s2b

Each row is OpenROAD report_power on one 2,000-clock VCD window inside conv2 (dump on at clock 206,285), from an SDF max_ss gate-level run of one MNIST image. Power corner and inputs, as pw_template.tcl loads them:

    read_liberty $PDK/sky130_fd_sc_hd/lib/sky130_fd_sc_hd__tt_025C_1v80.lib
    read_liberty $PDK/sky130_sram_macros/lib/sky130_sram_1kbyte_1rw1r_8x1024_8_TT_1p8V_25C.lib
    read_spef $R/spef/nom/mnist_cnn_top.nom.spef
    read_vcd -scope mnist_cnn_top VCDFILE

That is the nom_tt corner: the tt_025C_1v80 standard-cell liberty, the TT_1p8V_25C SRAM liberty and the nom SPEF.

These are conv2-window powers, not energy per inference. The per-inference figure is the phase-weighted 221.77 uJ of activity_power_s2b.

| image | digit | sequential mW | combinational mW | clock mW | macro (SRAM) mW | total mW | total minus macro mW | pw.log sha16 | VCD sha16 |
|---|---|---|---|---|---|---|---|---|---|
| 3 | 0 | 7.1545 | 1.3353 | 5.7705 | 26.8623 | 41.1221 | 14.2598 | 3636ab78f73a7b49 | 553305c2752d6569 |
| 2 | 1 | 7.1319 | 1.0750 | 5.7705 | 26.8623 | 40.8392 | 13.9770 | 16b45a6589b562cc | c0dd3200492f6aa3 |
| 1 | 2 | 7.1319 | 1.0750 | 5.7705 | 26.8623 | 40.8392 | 13.9770 | 16b45a6589b562cc | 474d4deb15dc20f6 |
| 4 | 4 | 7.1482 | 1.2544 | 5.7705 | 26.8623 | 41.0351 | 14.1728 | 1dbe86ecff584311 | a42685b6e62c39c2 |
| 8 | 5 | 7.1322 | 1.0790 | 5.7705 | 26.8623 | 40.8436 | 13.9813 | fbb1da9e2df2fac7 | d2da9558e3eacdcf |
| 11 | 6 | 7.1592 | 1.3771 | 5.7705 | 26.8623 | 41.1690 | 14.3067 | 0e0811a963a03df1 | 8cdb04b921e398cd |
| 61 | 8 | 7.1608 | 1.3806 | 5.7705 | 26.8623 | 41.1739 | 14.3116 | 59c5755923f4deea | e8c52e480f5993df |

Total: 40.8392 to 41.1739 mW, spread 0.82% over seven images. Images 1 and 2 give the same power, so there are six distinct values.
Macro (SRAM): 26.8623 to 26.8623 mW, spread 0.000%. The SRAM liberty charges internal power on every clock edge, so this term is set by the clock, not by the digit.
With data activity at zero the design takes 39.6744 mW (lowpower_idle_s2b_2026-11-21/idle.log), so the part that depends on the image is 1.1649 to 1.4995 mW, a spread of 28.7%. Total minus macro, 13.9770 to 14.3116 mW, also holds the clock power, 5.7705 mW in all seven.
All 7 power logs end with TCL DONE, and vcd_sha.txt has a line for each of the 7 VCDs.

## Images 1 and 2 give the same window

Image 1 (digit 2) and image 2 (digit 1) have different pixels (sha16 ba4c6370e4204e21 and bcca699acc0ed662) and both simulations MATCH their own digit, yet their pw.log files are identical (sha16 16b45a6589b562cc). Their shifted window VCDs differ in 4 bytes, all in the date line of the header (Fri Nov 27 13:05:16 2026 against 12:30:17), and their xcount.txt files are identical. Every net toggles the same way in both images over clocks 206,285 to 208,285. The other five digits each differ from image 1 in that window. The 2.39% spread of the image-dependent part is therefore what this one window shows; a window placed where conv2 works on the digit strokes may spread more.

## Digit 7 from activity_power_s2b

docs/evidence/activity_power_s2b_2026-11-18/README.md:14 gives the same conv2 window (+200,000, 2,000 clocks) for pixels_0.hex, digit 7, at the same corner: total 41.027 mW, macro 26.862, sequential 7.148, clock 5.771, combinational 1.247. It lies inside the range above. Digits 3 and 9 were not run.

## Files

run_dig.sh ran the seven digits in turn on the bench of activity_power_s2b_2026-11-18/sim, whose files were checked by sha256 against that folder before the run. Images 11 and 61 ran in a second guarded run after the first reached its 12,600 s cap during image 11; the stopped image 11 folder was set aside and the image rerun from the start. pw_template.tcl is the power script, with VCDFILE replaced by each digit's window VCD. pw_img<N>.log are the seven report_power logs, results.txt holds the RESULT and VCD window lines of each simulation, and vcd_sha.txt the sha256 prefix and size of each VCD; the VCDs are not committed. a24_table.py builds the table above from the logs. run_a24_dig.out, run_a24_dig_r1.out and the two guard logs record both runs.
