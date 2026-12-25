# Reset release time in SDF simulation, s2b

rst falls at 23 different times after a rising clock edge at the port: 14 at min_ff_n40C_1v95 and 9 at max_ss_100C_1v60, clock 15.5 ns. At each of the next five edges the bench waits 14.5 ns and samples rst_synced (_29162_/Q). sweep.csv has one row per run with these five values. sim_lines.txt has the values of both synchroniser flops.

- min_ff: with a release up to 0.922 ns after the edge, rst_synced is low after edge 1. From 1.045 ns on it is low after edge 2. At 0.972, 1.000 and 1.022 ns it is x after edge 1 and low after edge 2.
- max_ss: low after edge 1 up to 2.000 ns, after edge 2 from 2.900 ns on. At 2.700 ns it is x after edge 1 and low after edge 2.

In all 23 runs rst_synced is low from edge 2 on.

The reports column counts the timing violations that the simulator printed. It is a record, not a result: this simulator applies the recovery and removal limits wrongly (W-GLS-RST in docs/WAIVERS.md, gls_checks_rerun_s2b_2026-12). The x values appear only in the 4 runs with 4 reports. The sweep therefore shows the clock edge at which the reset ends. It does not show that recovery and removal are met.

Each run is run_gls3.sh from gls_sdf_checks_s2b_2026-12-04/scripts with +define+RSTONLY and +define+RSTD=<release in ns>. tb_change.diff has the change to the bench, inputs.sha256 the inputs.
