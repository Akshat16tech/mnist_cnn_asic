# Placement noise at a 20 ns clock (2026-10-01)

Question: how far does worst setup slack move when only placement changes? A timing change
from an RTL edit means something only if it is larger than this.

Method: tree f277e9b (RTL before the conv address rewrite), flow run to the end of global-route
timing repair (OpenROAD.ResizerTimingPostGRT) at CLOCK_PERIOD 20 with the SDC files in sdc20/,
then sta_grt.tcl: sky130_fd_sc_hd ss_100C_1v60, SRAM TT library, layer RC from
rc_calibration.env, parasitics from global route, propagated clocks. Only PL_TARGET_DENSITY_PCT
changes between the density runs. The synthesized netlist is byte-identical in every run
(netlists.sha256), so the differences come from placement alone.

| run | density | WNS (ns) | TNS (ns) | worst endpoint |
|---|---|---|---|---|
| p2n_before_20ns_d39 | 39 | -2.857 | -15.199 | _27199_/D |
| p2n_before_20ns | 40 | -2.446 | -12.545 | _27199_/D |
| p2n_before_20ns_d41 | 41 | -2.647 | -12.888 | _27198_/D |

Over the three densities: WNS mean -2.650 ns, range 0.411 ns, standard deviation 0.206 ns;
TNS range 2.654 ns. In all three the five worst endpoints are among the same six flops,
_27194_ to _27199_, the conv image-address registers.

p2n_after_20ns is the same recipe at density 40 on a tree whose RTL removes one unused wire.
Its synthesized netlist is identical to p2n_before_20ns and so is its worst slack (-2.446 ns):
for a given netlist the flow is deterministic.

Reading: density 40 is the best of the three, so comparing one run of a changed design against
-2.446 ns is biased against the change. The address rewrite is therefore compared as the mean
over the same three densities against -2.650 ns, and counts as a timing gain only if it exceeds
the 0.411 ns range. A second test that noise never passed here: the image-address flops leave
the five worst endpoints.

Files: p2n_runs.sh (baseline and wire-removal runs), p2n_noise.sh (41), p2n_noise39.sh (39),
sta_grt.tcl, sdc20/, runs.log, progress.csv, sta_<run>/ (sta.log, top5_end.rpt,
worst_path.rpt), netlists.sha256, MANIFEST.sha256.
