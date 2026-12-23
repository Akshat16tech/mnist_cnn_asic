# Slack at the block pins: block library against flat layout

ports.tsv gives setup and hold slack at 45 input and 9 output ports at the 9 corners, once on the final ODB of p119_final_t1550_s2b with its SPEF, and once on the Liberty file of the same corner in a wrapper with the same SDC. rst and the outputs driven by tie cells have no timed path. The scripts for max_ss are here; the other corners differ only in the library and SPEF names.

One control failed in the 9-corner run: worst hold of the flat layout at max_ff was read as 0.1444 ns, against 0.0643 ns in the record. A fresh session gives 0.0643 ns before and after the port queries, and all 54 hold slacks per port are equal to the first run (max_ff_hold_fresh.txt). Why the first run read 0.1444 was not found. At max_ss the same run read both worst slacks as in the record.
