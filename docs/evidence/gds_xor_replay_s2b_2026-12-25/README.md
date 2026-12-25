# XOR of the GDS of record against the replay

KLayout XOR of the s2b GDS (1fcb24d6a591cd39) against the GDS of the native replay r23n_post2 (35b18c9f4de54cb4), with the xor.drc of OpenLane 2.3.10 on one thread and no ignore list.

Result: 0 differing shapes on 52 layers. The two files have different hashes; rebuild_compare_s2b_2026-11-28 traces that to dates and the cell-name prefix. The same script on s2b and its parent gives 1,672,855 items (xor_t1550_s2b_2026-11-19), so it reports differences where there are some.

xor_run.sh is the script. Run time 546 s, peak memory 1.1 GB.
