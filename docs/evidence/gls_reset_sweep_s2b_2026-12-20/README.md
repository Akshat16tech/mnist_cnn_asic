# Reset release sweep in SDF gate-level simulation, s2b

Image 0 ran 17 times on the routed netlist at 15.5 ns under OSS-CVC, with rst released at a different time after a rising clock edge in each run: 9 times at min_ff_n40C_1v95 (0.6 to 12.0 ns) and 8 at max_ss_100C_1v60 (2.0 to 12.0 ns). releases.tsv lists them.

At all 17 release times image 0 gives the right digit and there are 0 X reads. The simulator's recovery and removal messages are not usable here: all 10 are for releases before the clock edge, which the SDF allows, and it gave none for a release about 295 ps after the edge at max_ss (calculated from the 2.4 and 2.6 ns runs). It applied the negative SDF recovery limits as positive. Release at the SET_B pins is not timed by STA (false path); it is covered by W-RSTSYNC. The deassert after the synchroniser is timed at 9 corners (LIM-03).

The runs use an earlier copy of the SRAM model that ignores the SDF read delay (gls_sram_read_delay_2026-12-21), so they say nothing about SRAM read timing.

Files: result.csv is the run script's table, reports.txt holds the 10 messages, run_gls3.sh and env_ren.sh are the scripts, inputs.sha256 lists the inputs. The simulation logs are outside git; releases.tsv has their sha256.
