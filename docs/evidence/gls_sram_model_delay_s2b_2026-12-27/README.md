# Read delay of three SRAM simulation models, s2b

One SRAM was read three times in OSS-CVC with a 15.5 ns clock and an SDF value of 5 ns from clock to dout1. The table gives the time from the falling clock edge to the data.

| Model | sha256 | DELAY in the model | Measured delay | WARN 616 lines | Used by |
|---|---|---|---|---|---|
| v2, models/sram_quiet_gls_v2.v of gls_sdf_checks_s2b_2026-12-04 | f0de67ce | 3 ns | 3.000 ns | 48 | the 40-run sample, the v2 runs of gls_sdf_checks_s2b_2026-12-04, the reset sweep |
| before, tb/gls/sram_gls.v at 61a8890 | 564020c8 | 0 | 0.000 ns | 48 | gls_checks_rerun_s2b_2026-12 |
| after, tb/gls/sram_gls.v at 483523b | a1761b62 | 0 | 5.000 ns | 0 | gls_sdf_500_max_ss_s2b_2026-12 |

The SDF value takes effect in the third model alone. The first two drop it (WARN 616) and show the delay written in the model, so the runs with v2 read the SRAM at 3 ns and not at zero. The comment in tb/gls/sram_gls.v that calls the delay zero in every SDF run holds for 564020c8. That file stays as it is, because its hash is in the inputs of the 500-image run.

The model of the earlier SDF runs, tb/test_top/sram_quiet.v, also has a DELAY of 3 ns and has no specify block. It was not run here.

tb.v and t5.sdf come from gls_sram_read_delay_2026-12-21; tb.v prints real time instead of whole nanoseconds. Each model has its compile and simulation log.
