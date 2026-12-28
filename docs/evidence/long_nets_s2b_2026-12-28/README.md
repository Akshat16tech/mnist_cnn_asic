# The 15 longest nets at max_ss

Of the 15 longest nets of the final layout, four belong to the clock and 11 are signals. The signals keep at least +9.9320 ns of setup, and the highest slew at a pin is 0.69 ns, against the 0.75 ns limit of the SDC.

The lengths are from wire_lengths.csv of step 06 (lengths.csv has the first 15). nets.tcl reads the final database, the max SPEF and the signoff SDC in OpenROAD, with the ss_100C_1v60 cell library and the SS estimate of the SRAM library. As a control it prints the worst setup slack of the block, 0.753381 ns, which is the value of the record.

table.txt has one row per net. Loads are all input pins of the net, antenna diodes included. The slew is printed with two digits. A clock net has no setup path through it as data, so its slack reads none.
