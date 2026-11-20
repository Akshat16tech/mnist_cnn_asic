# Reproduction gates, checked on the 2026-10-12 run

scripts/eco/repro_compare.py is the comparison step of scripts/reproduce_19ns.sh, moved out of the script and given five more gates:

- setup no worse than the reference by more than 0.1 ns at any corner;
- hold no worse than the reference by more than 0.010 ns, and at least 0.030 ns, at any corner;
- max slew violation count exactly 220 at each ss corner;
- db and spef of all 11 estimate-library STA Tcl files read from runs/ETAG/final/;
- the hybrid Magic DRC result line at COUNT 0, on top of the exit status gate in the script.

The bands are one-sided. The 2026-10-12 run improved hold over the reference at several corners, by 0.0871 ns at max_ss (0.7037 to 0.7908), so a two-sided 0.010 ns band would fail it on improvements.

compare_1012.txt is the script run on the outputs kept in repro_19ns_2026-10-12 against eco_19ns_2026-10-08. No gate fails, and the verdict is REVIEW, as it was on 12 October: non-timing metrics differ from the reference by more than 1 %.

set -e is not used in reproduce_19ns.sh: it assigns counts such as NS=$(grep -c ...), and grep -c exits 1 on a count of 0.
