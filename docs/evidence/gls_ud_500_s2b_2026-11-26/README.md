# 500 MNIST images, unit-delay GLS on the s2b final netlist, 2026-11-26

Final netlist of p119_final_t1550_s2b (inputs.sha256), CVC, 15.5 ns clock, unit delay with functional cell models, FV=0 for the base_r[0] start value (see gls_ud_fv_start_value_s2b_2026-11-26). Each image runs scripts/run_gls3.sh nosdf from scripts/v11u.sh with:

    RUNTAG=_ud_img$i IMGFILE=pixels_$i.hex EXTRA_DEFS="+define+FV=0 +define+UNIT_DELAY=#1 +define+TPERIOD=15.5 +define+IMGNO=$i +define+EXPECTD=$g +define+FUNCTIONAL" bash ./run_gls3.sh nosdf

results.csv holds one row per image, parsed from the RESULT line of each run log; excerpts/result_lines.txt holds those lines as logged.

| check | value |
|---|---|
| distinct images | 500 (0-499) |
| MATCH, digit equal to expected | 500 |
| x_reads above 0 | 0 |
| timing violations above 0 | 0 |
| polls | 69527 |
| time_ns | 5485831000 |
| tb_gls.v sha across 504 run folders | 6a431739 |

| run log | images | range | first result | last result |
|---|---|---|---|---|
| run_v11u_smoke.out | 1 | 0-0 | 2026-11-25 23:14:47 | 2026-11-25 23:14:47 |
| run_v11u_a.out | 35 | 1-35 | 2026-11-25 23:30:20 | 2026-11-26 01:15:38 |
| run_v11u_a2.out | 207 | 36-242 | 2026-11-26 09:09:59 | 2026-11-26 20:03:41 |
| run_v11u_a3.out | 7 | 243-249 | 2026-11-26 20:22:30 | 2026-11-26 20:46:55 |
| run_v11u_b.out | 35 | 250-284 | 2026-11-25 23:30:25 | 2026-11-26 01:15:27 |
| run_v11u_b2.out | 208 | 285-492 | 2026-11-26 09:10:06 | 2026-11-26 20:05:34 |
| run_v11u_b3.out | 7 | 493-499 | 2026-11-26 20:22:37 | 2026-11-26 20:47:04 |

Image 0 is the smoke run of 25 Nov (run_v11u_smoke.out, 2026-11-25 23:14:47). a2 and b2 stopped when Windows restarted at 20:06 on 26 Nov; a3 and b3 resumed from the next image.

Partial folders: images 36 and 285 were stopped at 01:15 on 26 Nov and images 243 and 493 by the Windows restart at 20:06. Each is kept in ~/s_v11u with _killed_ and the stop time in its name, and each was rerun from the start by the next run (a2, b2, a3, b3). Their partial output is not used.
