# Clock latency and hold-fix cells of p63_19ns_eco, 2026-10-14

Read-only OpenSTA on the signed-off database with the corner setup of docs/evidence/input_hold_cells_19ns_2026-10-14 (corner cell Liberty, SRAM SS/FF estimate Liberty, max or min SPEF, syn/constraints.sdc, propagated clock).

- tcl/: the measurement script and the three run scripts (latency and skew at max_ss and min_ff; report_checks -through every hold cell at min_ff).
- reports/sinks_*.tsv: arrival at every flop CLK and SRAM clk0/clk1 pin, its clock net and driver.
- reports/latency_skew_*.log, reports/hold_cells_min_ff.log: the raw tool output.
- hold_capture_min_ff.tsv: per hold cell, the endpoint of its worst hold path, the capture clock pin, its latency and the hold slack.
- hold_insert_lines.txt: the hold-buffer counts logged by the two resizer steps of p51_19ns.
- summary.txt: every number quoted in D-067, computed from the files above.

Limits: two corners; SRAM timing from the estimate libraries; 238 drivers unannotated as in the signoff STA; hold slack only at min_ff (max_ff, the worst hold corner, not measured).
