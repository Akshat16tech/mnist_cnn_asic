# RTL regression on 500 MNIST images in three shards

RTL of record (vtop.txt names the last commit that touched rtl/), Verilator 5.048 with --timing, cocotb 2.0.1, test_gls_list in tb/test_top. v12.sh runs one build pass on image 0, then three shards in parallel under scripts/run/run_guarded.sh: images 0 to 166, 167 to 333 and 334 to 499. Each shard appends one row per image to its CSV (idx, rtl, label, py, sim_ns, wall_s) and skips images already there.

## Result

tally.txt: PASS. 500 rows, 500 distinct images, 0 to 499. The RTL digit equals the INT8 model on 500 of 500 and the label on 497; the three label misses are images 340, 449 and 460, the same as in rtl_regression_ede98fd_2026-10-28. Each shard ends with TESTS=1 PASS=1 FAIL=0 (shard_a.xml, shard_b.xml, shard_c.xml and the run logs).

Wall time averaged 51.9 s per image in each shard, with three shards running at once.

The simulation binary sim_build/Vtop was reused from the earlier build in tb/test_top; make did not rebuild it because no RTL file is newer. vtop.txt gives its sha256 and time stamp next to the last commit that touched rtl/.

## Files

v12.sh and tally.sh are the scripts as run. shard_*.csv, shard_*.xml and run/ hold the results and logs. tally.txt is the pass line.
