# SRAM clock leaves, two CTS settings (D-076)

Evidence for D-076. Two single-key changes of pnr/openlane/config_ring_c40_h10.json, both judged against p89_19ns_ring_c40h10 and p90_19ns_ring_c40h10_ant: ctsss sets CTS_CORNERS to max_ss_100C_1v60, cd50 sets CTS_SINK_CLUSTERING_MAX_DIAMETER from 100 to 50. ctsss was stopped after its full run (p111_19ns_ring_c40h10_ctsss, no antenna ECO); cd50 ran through the ECO (p111_19ns_ring_c40h10_cd50_ant).

clkcmp_2026-10-26/ and clkcmp_2026-10-27/ hold the arrival at every flop and SRAM clock pin at max_ss and min_ff, the SRAM clock pin slews and report_clock_skew for each run, made by scripts/clock_cmp_v1.sh with the D-067 measurement script. summary.tsv in each is the table D-076 quotes; the 10-27 folder also holds the three hold-margin runs of D-077, which share p90's tree.

clk22_decomp/ is the walk of p90's SRAM clock nets back to their drivers (scripts/clock_decomposition.py), the source of the clknet_5_21 and clknet_5_0 findings.

metrics/ has final/metrics.json of p89_19ns_ring_c40h10, p90_19ns_ring_c40h10_ant, p111_19ns_ring_c40h10_ctsss and p111_19ns_ring_c40h10_cd50_ant, and the CTS-0018 and RSZ-0032 lines of each.

lib_flat.txt is the check that all 56 tables of sky130_sram_1kbyte_1rw1r_8x1024_8_TT_1p8V_25C.lib repeat the same row along index_1 (scripts/lib_flat.py).

queue/ has p111.sh and its done log, including the hand stop of the ctsss queue at 19:52.
