# Hold-fix cells on the AXI input paths of p63_19ns_eco (2026-10-14)

Read-only STA of the signed-off database p63_19ns_eco at max_ss_100C_1v60 and min_ff_n40C_1v95, with the corner setup
of docs/evidence/signoff_audit_2026-10-13/sta_tcl (cell Liberty of the corner, SRAM SS/FF estimate Liberty, max or min
SPEF, syn/constraints.sdc, propagated clocks). The queries are in tcl/, the raw reports in reports/, the parsed values in
paths.tsv and table.tsv, and the checks against the values first seen in the terminal in check.txt.

Why the cells exist: the SDC sets the AXI input delay to -min 0.3 ns and -max 6.0 ns against the ideal clock at the
port, with no clock latency modelled, while the capturing flops sit behind the propagated clock tree. Hold repair adds
delay cells on the input paths to cover that latency at the fast corner. The same cells are about three times slower at
max_ss and sit on the input setup paths.

table.tsv lists the hold-fix cells on the setup path s_awvalid to _28580_/D: delay at both corners, and the endpoints
whose hold path at min_ff runs through the cell output (report_checks -through -format end -group_count 60
-endpoint_count 1; no cell reached 60). OWN means the only such endpoint is _28580_/D; SHARED means the cell also serves
other endpoints.

Limits: two corners only; the SRAM uses the estimate libraries at both corners; 238 drivers are unannotated, as in the
signoff audit (risk register A6); the endpoint lists come from hold paths at min_ff and show the endpoint set, not how
much delay each endpoint needs.

## Values (from paths.tsv and table.tsv)

```
corner	query	startpoint	endpoint	input_delay_ns	hold_cells	hold_cell_sum_ns	capture_latency_ns	slack_ns
max_ss_100C_1v60	worst_setup	_28760_	_29002_	None	0	0.0000	None	2.9342
max_ss_100C_1v60	awvalid_setup	s_awvalid	_28580_	6.0	9	8.5428	2.8094	2.9766
max_ss_100C_1v60	worst_input_hold	s_awaddr[3]	_28529_	0.3	3	2.3381	2.9517	1.1545
max_ss_100C_1v60	awvalid_hold	s_awvalid	_28529_	0.3	4	3.5253	2.9517	2.1638
min_ff_n40C_1v95	worst_setup	u_feat_buf.g_sram[4].u_sram	_29069_	None	0	0.0000	None	7.0523
min_ff_n40C_1v95	awvalid_setup	s_awvalid	_28580_	6.0	9	2.8658	1.0657	9.4421
min_ff_n40C_1v95	worst_input_hold	s_rready	_28585_	0.3	4	1.2218	1.1926	0.3374
min_ff_n40C_1v95	awvalid_hold	s_awvalid	_28529_	0.3	4	1.1219	1.1125	0.6046

cell	type	max_ss_delay_ns	min_ff_delay_ns	hold_endpoints_min_ff	first_endpoint	class
hold208	dlygate4sd3_1	1.1602	0.3878	55	_28529_/D	SHARED
hold191	dlygate4sd3_1	1.1851	0.3877	55	_28529_/D	SHARED
hold209	dlygate4sd3_1	1.1871	0.3890	55	_28529_/D	SHARED
hold192	buf_2	0.3639	0.1362	55	_28529_/D	SHARED
hold193	buf_4	0.3362	0.1268	20	_28584_/D	SHARED
hold194	dlygate4sd3_1	1.3275	0.4436	19	_28568_/D	SHARED
hold168	buf_4	0.5030	0.1545	19	_28568_/D	SHARED
hold151	dlygate4sd3_1	1.2846	0.4471	10	_28573_/D	SHARED
hold156	dlygate4sd3_1	1.1952	0.3931	1	_28580_/D	OWN
```
