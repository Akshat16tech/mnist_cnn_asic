# Tap cell reach of s2b

tap_reach.py reads the final DEF of s2b, pnr/openlane/runs/p119_final_t1550_s2b/final/def/mnist_cnn_top.def, and takes cell widths from sky130_fd_sc_hd.lef and sky130_ef_sc_hd.lef. For every placed sky130_fd_sc_hd or sky130_ef_sc_hd cell other than the tap cell it measures the distance from the left and right cell edges to the nearest tapvpwrvgnd centre in the same row or the rows directly above and below, and keeps the larger of the two.

python3 tap_reach.py <def> sky130_fd_sc_hd.lef sky130_ef_sc_hd.lef

| Item | Value |
|---|---|
| Components read | 176,836 |
| Tap cells | 22,782 |
| Rows with taps | 733 |
| Row pitch | 2.72 um |
| Cells checked | 154,043 |
| Cells more than 15 um from a tap | 0 |
| Worst distance | 13.57 um |

The worst cell is PHY_EDGE_ROW_0_Right_0, the decap_3 endcap at the right end of row 0 (x 2052.06 um, y 32.64 um). The flow placed taps with FP_TAPCELL_DIST 13.

The 15 um limit is the sky130 latch-up rule for diffusion to the nearest opposite tap (LU.2 and LU.3). The distances above are horizontal. With a vertical offset of two row heights, 5.44 um, the worst case is the diagonal, 14.62 um, still under 15 um. The 11 SRAMs are not among the 154,043 cells checked. This is a placement check on the DEF and does not replace the latch-up checks in a DRC deck. tap.txt is the script output.
