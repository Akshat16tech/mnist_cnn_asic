# Wire R and C with the calibration file and with the tech LEF

The values of pnr/openlane/rc_calibration.env reached OpenROAD: the database after global placement (step 27 of p119_final_t1550) stores them. In the file met1 has 1.0179e-03 kohm/um; at the width of 0.14 um that is 0.142506 ohm per square, the stored number (stored.log). The tech LEF has 0.125 (lef.txt).

rc.tcl estimates the wires of that database three times with estimate_parasitics -placement: with the values as stored, with the file loaded again, and with the values of the tech LEF put back on met1 to met5. The first two give the same sums. Against the tech LEF the file gives 2.01 times the C and 1.14 times the R on all three nets, which are its two factors (spef_sums.txt).

| Net | Wire C, file, pF | Wire C, tech LEF, pF | Wire R, file, kohm | Wire R, tech LEF, kohm |
|---|---|---|---|---|
| clk | 5.968 | 2.969 | 18.44 | 16.18 |
| _11016_ | 3.070 | 1.527 | 9.370 | 8.219 |
| rst_synced | 1.279 | 0.636 | 3.848 | 3.375 |

R is the sum of all segments of a net. Step 27 is before clock tree synthesis, so clk is one net without buffers there. The runs were made on 2026-12-28 with the nom_tt cell library. The three SPEF files are outside git, with their sha256 in spef.sha256.
