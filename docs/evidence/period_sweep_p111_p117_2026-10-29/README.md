# Summary of the p111 to p117 runs

sweep_summary_v1.py reads each full run (not the _pdn probes) and writes one row to sweep_p111_p117_2026-10-29.tsv (19 runs; the period column gives each run's clock): period, setup worst slack at max_ss, hold at max_ff and min_ff, max-slew count, SRAM address pins above 0.077 ns at max_ss, antenna nets, route wirelength, and the resolved.json keys that differ from the reference run p111_19ns_ring_c40h10_cd50. A row reads MISSING where the run has no final/metrics.json.

These runs predate the layout of record.
