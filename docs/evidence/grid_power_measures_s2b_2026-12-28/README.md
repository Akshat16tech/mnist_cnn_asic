# Grid and power measurements on s2b

The power straps block 8.2 % of the met4 tracks and 39.3 % of the met5 tracks. One met5 strap at the 40 um pitch drops 1.302 mV by hand calculation at max_ff. Vectorless power is 48.689 mW at nom_tt.

track_blockage.txt and grid_calc_max_ff.txt come from the two awk files here. corner_table.txt lists the libraries that the 9 STA logs name, power_basis.txt the power of each run and corner in W, and inputs.sha256 the files that were read.

A track counts as blocked when its center is within 0.55 um of a met4 strap edge or 2.4 um of a met5 strap edge. That is the spacing next to a wide wire, 0.4 and 1.6 um, plus half a wire. The share is over all tracks and the core length, without the blockage of the SRAMs.

The strap calculation takes 27.02 mA, which is 52.683 mW at 1.95 V, spread evenly over the core, and feeds each strap from both ends. The peak drop is then I x R / 8, with 0.0285 ohm per square, 3.0 um width and 2,023.08 um length. The via4 limit is 2.49 mA. It leaves out met4, the vias and the rails.

All 9 corners read one SRAM library, 7cd70c91074a336d. With the activity of the inputs set to 0.2, power at nom_tt is 48.806 mW. The logs of these runs are in power_checks_s2b_2026-12-15.
