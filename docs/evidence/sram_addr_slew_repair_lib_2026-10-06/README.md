# SRAM address-pin slew: repair-only Liberty, negative result (2026-10-06)

Question: does the flow's resizer bring the 220 SRAM address pins (addr0 and addr1 on 11 macros) to 0.077 ns at max_ss (the D-060 target) when the SRAM Liberty it repairs against carries max_transition 0.077 ns on those pins instead of the vendor 0.04 ns?

Answer: no. Run p4slew_r1 on the adopted floorplan ends with 220 of 220 address pins above 0.077 ns at max_ss, median 0.1547 ns, worst 0.3672 ns. The adopted-floorplan run p4trial_r2 had 219 of 220, median 0.1362 ns, worst 0.4297 ns. The configuration is not adopted (D-064).

## What was run

- lib/sky130_sram_1kbyte_1rw1r_8x1024_8_TT_1p8V_25C_repair_addr_0p077.lib: the vendor TT Liberty with exactly two lines changed (addr0 and addr1 max_transition 0.04 to 0.077); the diff is in chain/chain.log.
- config_slewfix.json: pnr/openlane/config.json with only the MACROS lib entry pointing at the repair copy (checked in chain/chain.log). As run, the copy sat in pnr/openlane/lib/sram_repair; both files were moved here after the run.
- OpenLane 2.3.10 with Magic 8.3.489 and the repo's rc_calibration.env, launched by chain/chain.sh. Runtime 1:17:33, peak RSS 4,843,544 kB (chain/time_p4slew_r1.txt).

## Corners (stage_table.txt, part A)

The resizer steps (repair after global placement and after global routing) load RSZ_CORNERS: max_ss_100C_1v60, max_tt_025C_1v80, nom_tt_025C_1v80, min_ff_n40C_1v95. The mid-flow STA steps 35 and 44 report only DEFAULT_CORNER nom_tt_025C_1v80. Step 56 (post-route STA) reports all 9 corners.

## Address-pin slew by stage (stage_table.txt, part B)

Counts of pins above 0.077 ns compare across the two runs. Medians do not for the repair run before step 56, because its reports list only pins above its 0.077 limit.

| stage and corner | p4trial_r2 (limit 0.04): above 0.077 / median / worst | p4slew_r1 (limit 0.077): above 0.077 / worst |
|---|---|---|
| 35, after repair at global placement, nom_tt | 107 / 0.0757 / 0.2510 | 203 / 0.2501 |
| 44, after repair at global routing, nom_tt | 154 / 0.1006 / 0.2234 | 210 / 0.2309 |
| 56, post-route, nom_tt | 140 / 0.0839 / 0.2588 | 193 / 0.2148 |
| 56, post-route, max_ss | 219 / 0.1362 / 0.4297 | 220 / 0.3672 (median 0.1547) |

## Causes

Measured: the resizer repairs toward the limit it is given. With the looser limit more pins end above 0.077 ns at every stage (nom_tt: 107 to 203, 154 to 210, 140 to 193; max_ss post-route: 219 to 220). Only the worst pin improved (0.4297 to 0.3672 ns at max_ss).

Corrected reading: a working note compared the step 35 median at nom_tt (0.0757 ns) with the step 56 median at max_ss (0.1362 ns), a ratio of 1.80, and called it a wiring-estimate gap. At equal corner the ratio is 1.11 (nom_tt, step 35 to step 56); the step 44 estimate (0.1006 ns) is above the extracted value. The difference is mostly corner: at step 56 the max_ss median is 1.62 times the nom_tt median.

Open: the resizer already repairs at max_ss_100C_1v60, so repairing at the slow corner is not a new lever. Why it stops near a 0.136 ns median at max_ss with a 0.032 ns target (0.04 ns less the 20 % margin) is not explained here; step 35 and 44 do not report max_ss.

## Timing and checks

Vendor-Liberty STA on the same database (sta2/, part D of stage_table.txt): all 9 corners positive and equal to the flow's STA within 0.0001 ns. Worst setup +1.9859 ns at max_ss (p4trial_r2: +2.2635 ns); worst hold +0.1101 ns at min_ff. Address pins in that STA: all 220 above 0.04 and 0.077 ns (sta2/addr_pins_vendor.csv). It prints slews with 2 decimals, the flow report with 6; all 220 pins agree after rounding (part C), largest difference 0.0050 ns.

Final metrics (reports/p4slew_r1_final_metrics.json): KLayout DRC 0, LVS 0, XOR 0, routing DRC 0. Magic DRC is off (RUN_MAGIC_DRC false in config.json, as in the signoff run). Instance counts, power, antenna and the resizer's slew counts after global placement and global routing are in chain/summary.txt and reports/rsz_lines.txt.

## First STA attempt (kept)

sta_attempt1/ is the chain's first vendor-Liberty STA. Its body.tcl called find_timing_paths -group_path_count, which this OpenROAD rejects (STA-0563), so no corner reported a value. The chain summary then counted the empty result as zero address-pin violations; its "addr pins <= 0.077 (vendor STA) yes" line in chain/summary.txt is wrong. sta2/ is the corrected run.

## Files

chain/ (chain.sh, chain.log, status.txt, summary.txt, time_p4slew_r1.txt, flow.out.gz), config_slewfix.json, lib/, reports/ (checks.rpt from steps 35, 44 and all step 56 corners of both runs; resizer RSZ lines; final metrics of p4slew_r1), sta_attempt1/, sta2/, stage_table.txt, MANIFEST.sha256.
