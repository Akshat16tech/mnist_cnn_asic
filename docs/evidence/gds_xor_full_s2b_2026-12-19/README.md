# Full XOR of the two s2b GDS streams

Magic stream (13-magic-streamout, 1fcb24d6) against KLayout stream (14-klayout-streamout, 4c77f841) of p119_final_t1550_s2b (inputs.sha256), with the flow's xor.drc and no ignore list. The flow's own XOR ignores 235/4 and 81/14 (17-klayout-xor/COMMANDS).

Total 16 differences, all on 81/14 (run_xor_full.out). The 16 markers are 500 um tiles of one rectangle, 271.225,282.4 to 1812.57,1808.56 um. Their areas add up to the area of that box, 2352339.085 um2 (xor.xml). The die is 2084.08 x 2058.56 um.

81/14 is areaid.lowTapDensity and 235/4 is prBoundary.boundary (sky130A.lyp lines 6034 and 33, open_pdks 0fe599b2). The only difference between the two streams is this one marker rectangle on 81/14. 235/4 and every other layer are equal.

Wall time 9 min 56 s, peak memory 1.1 GB (time.txt).
