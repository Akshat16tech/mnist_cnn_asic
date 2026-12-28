# Checking the headline numbers

Each row gives a number, the file it is read from and the line to look for. Paths are
under docs/evidence. The files were written by a tool or a script, except
the facts.txt of the 40-run sample. The block at the end checks every row in a few
seconds from a clone. It reads files only and exits with status 1 if any line is FAIL.

| Claim | File | Line to find | Made by |
|---|---|---|---|
| Setup +0.7534 ns at max_ss | sta_est_9corner_s2b_2026-10-30/est_v3b/max_ss_100C_1v60.log | `worst slack 0.7534` | est_v3b/max_ss_100C_1v60.tcl with est_v3b/common.tcl, OpenSTA |
| Hold +0.0643 ns at max_ff | sta_est_9corner_s2b_2026-10-30/est_v3b/max_ff_n40C_1v95.log | `worst slack 0.0643` | est_v3b/max_ff_n40C_1v95.tcl |
| Setup -0.2466 ns at 14.5 ns, max_ss, reg to reg, so zero at 14.7466 ns | period_sweep_s2b_2026-11-19/down/p14.5_max_ss_100C_1v60.log | `PG all max 1 -0.2466 _29279_/Q _29726_/D` | the sweep SDCs in down/ |
| 615 antenna diodes | drc_record_s2b_2026-11-20/diode_counts.txt | `615 pnr/openlane/runs/p119_final_t1550_s2b/final/def/mnist_cnn_top.def` | a count of diode cells in the final DEF |
| LVS, 24,468 devices on both sides | lvs_transistor_s2b_2026-11-20/run/lvs4b.log.txt | `Circuit 1 contains 24468 devices, Circuit 2 contains 24468 devices.` and `Circuits match uniquely.`; the one-net canary gives `Top level cell failed pin matching.` | lvs4b.sh, Magic 8.3.489 extraction and Netgen |
| Static IR 1.99 mV on VDD and 2.00 mV on VSS, 210 met5 sources, 200 at the strap ends on the two edges and 10 further in, ff 1.95 V, run 2 of 3 | ir_em_s2b_210_2026-11-28/ir_edge210_r2.log | `Worstcase IR drop: 1.99e-03 V` and `Worstcase IR drop: 2.00e-03 V` | ir_edge210_r2.tcl, OpenROAD PSM |
| 347,627 clocks, 5.3882 ms, 221.77 uJ, 41.159 mW | activity_power_s2b_2026-11-18/run_g10sdf.out | `start to done 347627 clocks = 5.3882 ms; energy 221.77 uJ per inference; average 41.159 mW` | power/energy2.py on the SDF simulation of image 0 |
| 221.7740 uJ from start to done, summed over the phases | activity_power_phases_s2b_2026-11-21/energy.txt | `total_uJ 221.7740` | energy_phases.py on the power report of each phase |
| 99.03 % on 10,000 test images, which also picked the training epoch (LIM-25), FP32 and INT8 | accuracy_fp32_10k_2026-10-28/summary.txt | `FP32 correct 9903 / 10000 = 99.03 %` and `INT8 golden correct 9903 / 10000` | fp32_eval_v1.py |
| 2,810 hold cells | hold_attribution_s2b_2026-11-20/hold_class.txt | `hold paths 2810` | hold_class.py on the final netlist |
| Reset removal -1.1424 ns at min_ff with the rst false path left out | reset_timing_10corners_s2b_2026-12-25/summary.txt | `RST min_ff_n40C_1v95 _29162_ removal -1.1424` | rst.tcl, OpenSTA |
| SDF gate-level simulation, 50 of 50 at max_ss | gls_sdf_50img_s2b_2026-11-23/run_smoke.out and run_full.out | 1 and 49 lines with ` MATCH ` | v11b.sh and run_gls3.sh, OSS-CVC, about 22 min per image |
| SDF gate-level simulation with SRAM checks, 500 of 500 at max_ss | gls_sdf_500_max_ss_s2b_2026-12/result.csv | 500 lines with ` MATCH ` and 0 in the columns violations and sram_violations | tb/gls/run_one.sh, OSS-CVC, one image per run |
| SDF gate-level simulation, 50 of 50 at min_ff | gls_sdf_minff_50img_s2b_2026-11-24/excerpts/result_minff.csv | 50 lines with ` MATCH ` | run_gls3.sh, OSS-CVC |
| SDF gate-level simulation, 500 of 500 at min_ff without SRAM checks, 499 compiled and image 180 in interpreted mode | gls_sdf_500_s2b_2026-12-04/results_15p5.csv and gls_sdf_img180_interp_s2b_2026-12-21/summary.txt | 499 images at min_ff with ` MATCH ` and 0 in the column timing_violations; the RESULT line of image 180 with ` MATCH ` and `timing violations 0` | run_gls3.sh, and OSS-CVC with +interp for image 180 |
| SDF simulation with SRAM and reset checks on, 40 of 40 over 20 images at max_ss and min_ff, 0 SRAM violations | gls_sdf_sram_sample_s2b_2026-12-05/facts.txt | `39 of 39 MATCH with x_reads 0`, `RESULT image=180 digit=1 expected=1 MATCH`, `SRAM timing violations 0 at both corners` and `the SRAM SETUP and HOLD checks did apply` | sample_launch_v3.sh, OSS-CVC; facts.txt is a written summary that names the source of each line |
| SDF simulation of image 0 at min_ff with the reset checks on: 4 violation reports, all on the reset flops _29161_ and _29162_, waived as W-GLS-RST | gls_sdf_checks_s2b_2026-12-04/runs/runs.csv | `run3_sdf_min_ff_n40C_1v95_15.5_img0_lib3,0,4,0,4` | OSS-CVC, the runs of set lib3 |
| The reset reports in 21 run folders at min_ff: 4 on the reset flops and 0 on the SRAM in each (W-GLS-RST) | gls_sdf_sram_sample_s2b_2026-12-05/violations/md5_check.txt | 21 result lines with `min_ff` that end in `sram 0 dfstp 4` | sample_launch_v3.sh, OSS-CVC |
| Equivalence, 6,092 checks, 6,037 proven in the first run | equivalence_s2b_2026-10-29/rtl_to_synthesis/stat_gate.txt | `checks 6092: SAT 0, UNSAT 6037, UNDEC 55` | build14.py, Yosys and ABC |
| Equivalence, the 55 left by the first run | equivalence_s2b_2026-10-29/rtl_to_synthesis/undec_gate.tsv, undec_prove17/result.tsv, and the result*.tsv files of the three equiv_casesplit folders | an UNSAT line for the check itself, or for each of its 4 multiplier constants | prove runs and case_split.py, Yosys and ABC |
| Equivalence, the last 6 of those checks | equiv_casesplit2_1452_s2b_2026-11-24/result.tsv and equiv_casesplit2_1454_1462_s2b_2026-11-24/result_14*.tsv | 24 lines with UNSAT, 4 sub-cases for each check | case_split2.py, Yosys and ABC |

The block first checks ten folders against their MANIFEST.sha256, so an
edited result file shows up as a failed hash before its line is read.

```bash
(
cd docs/evidence || exit 1
fail=0
for d in sta_est_9corner_s2b_2026-10-30 drc_record_s2b_2026-11-20 lvs_transistor_s2b_2026-11-20 ir_em_s2b_2026-10-30 accuracy_fp32_10k_2026-10-28 hold_attribution_s2b_2026-11-20 ir_em_s2b_210_2026-11-28 gls_sdf_sram_sample_s2b_2026-12-05 gls_sdf_500_max_ss_s2b_2026-12 reset_timing_10corners_s2b_2026-12-25; do
  if (cd $d && sha256sum -c --quiet MANIFEST.sha256); then echo "PASS manifest $d"; else echo "FAIL manifest $d"; fail=1; fi
done
k(){ if grep -qF -- "$3" "$2"; then echo "PASS $1"; else echo "FAIL $1"; fail=1; fi; }
k setup sta_est_9corner_s2b_2026-10-30/est_v3b/max_ss_100C_1v60.log 'worst slack 0.7534'
k hold sta_est_9corner_s2b_2026-10-30/est_v3b/max_ff_n40C_1v95.log 'worst slack 0.0643'
k period period_sweep_s2b_2026-11-19/down/p14.5_max_ss_100C_1v60.log 'PG all max 1 -0.2466 _29279_/Q _29726_/D'
k diodes drc_record_s2b_2026-11-20/diode_counts.txt '615 pnr/openlane/runs/p119_final_t1550_s2b/final/def/mnist_cnn_top.def'
k lvs lvs_transistor_s2b_2026-11-20/run/lvs4b.log.txt 'Circuit 1 contains 24468 devices, Circuit 2 contains 24468 devices.'
k lvs_match lvs_transistor_s2b_2026-11-20/run/lvs4b.log.txt 'Circuits match uniquely.'
k lvs_canary lvs_transistor_s2b_2026-11-20/run/lvs4b.log.txt 'Top level cell failed pin matching.'
k ir_vdd ir_em_s2b_210_2026-11-28/ir_edge210_r2.log 'Worstcase IR drop: 1.99e-03 V'
k ir_vss ir_em_s2b_210_2026-11-28/ir_edge210_r2.log 'Worstcase IR drop: 2.00e-03 V'
k power activity_power_s2b_2026-11-18/run_g10sdf.out 'start to done 347627 clocks = 5.3882 ms; energy 221.77 uJ per inference; average 41.159 mW'
k energy activity_power_phases_s2b_2026-11-21/energy.txt 'total_uJ 221.7740'
k fp32 accuracy_fp32_10k_2026-10-28/summary.txt 'FP32 correct 9903 / 10000 = 99.03 %'
k int8 accuracy_fp32_10k_2026-10-28/summary.txt 'INT8 golden correct 9903 / 10000'
k hold_cells hold_attribution_s2b_2026-11-20/hold_class.txt 'hold paths 2810'
k reset_removal reset_timing_10corners_s2b_2026-12-25/summary.txt 'RST min_ff_n40C_1v95 _29162_ removal -1.1424'
q=equivalence_s2b_2026-10-29/rtl_to_synthesis
k equiv_first $q/stat_gate.txt 'checks 6092: SAT 0, UNSAT 6037, UNDEC 55'
left=$(awk 'FILENAME ~ /undec_gate/ {id[$1]; t++; next} $2 == "UNSAT" {done[$1]; next} $3 == "UNSAT" {c[$1, $2] = 4; next} $3 ~ /=/ && $4 == "UNSAT" {c[$1, $2]++}
  END {split("0 11882 25890 27743", m); for (i in id) {if (i in done) continue; for (j in m) if (c[i, m[j]] < 4) {n++; break}} print (t == 55 ? n + 0 : "wrong count")}' $q/undec_gate.tsv $q/undec_prove17/result.tsv equiv_casesplit*/result*.tsv)
if test "$left" = 0; then echo "PASS equiv_rest 55 of 55"; else echo "FAIL equiv_rest $left left"; fail=1; fi
n=$(cat equiv_casesplit2_1452_s2b_2026-11-24/result.tsv equiv_casesplit2_1454_1462_s2b_2026-11-24/result_14*.tsv | grep -c UNSAT)
if test "$n" = 24; then echo "PASS equivalence_last6 24 UNSAT"; else echo "FAIL equivalence_last6 $n UNSAT"; fail=1; fi
n=$(cat gls_sdf_50img_s2b_2026-11-23/run_smoke.out gls_sdf_50img_s2b_2026-11-23/run_full.out | grep -c ' MATCH ')
if test "$n" = 50; then echo "PASS gls 50 MATCH"; else echo "FAIL gls $n MATCH"; fail=1; fi
n=$(awk -F, '/ MATCH / && $10 == 0 && $11 == 0 {c++} END {print c + 0}' gls_sdf_500_max_ss_s2b_2026-12/result.csv)
if test "$n" = 500; then echo "PASS gls_500 500 MATCH, 0 violations"; else echo "FAIL gls_500 $n MATCH with 0 violations"; fail=1; fi
n=$(grep -c ' MATCH ' gls_sdf_minff_50img_s2b_2026-11-24/excerpts/result_minff.csv)
if test "$n" = 50; then echo "PASS gls_minff 50 MATCH"; else echo "FAIL gls_minff $n MATCH"; fail=1; fi
n=$(awk -F, '$1 ~ /^min_ff/ && / MATCH / && $12 == 0 && s[$2]++ == 0 {c++} END {print c + 0}' gls_sdf_500_s2b_2026-12-04/results_15p5.csv)
if test "$n" = 499 && grep -q '^RESULT image=180 .* MATCH ' gls_sdf_img180_interp_s2b_2026-12-21/summary.txt && grep -qx 'timing violations 0' gls_sdf_img180_interp_s2b_2026-12-21/summary.txt; then echo "PASS gls_minff_500 499 and image 180, MATCH, 0 violations"; else echo "FAIL gls_minff_500 $n MATCH with 0 violations, or image 180"; fail=1; fi
k sample_match gls_sdf_sram_sample_s2b_2026-12-05/facts.txt '39 of 39 MATCH with x_reads 0'
k sample_img180 gls_sdf_sram_sample_s2b_2026-12-05/facts.txt 'RESULT image=180 digit=1 expected=1 MATCH'
k sample_sram gls_sdf_sram_sample_s2b_2026-12-05/facts.txt 'SRAM timing violations 0 at both corners'
k sample_checks_on gls_sdf_sram_sample_s2b_2026-12-05/facts.txt 'the SRAM SETUP and HOLD checks did apply'
k gls_reset_4_reports_W-GLS-RST gls_sdf_checks_s2b_2026-12-04/runs/runs.csv 'run3_sdf_min_ff_n40C_1v95_15.5_img0_lib3,0,4,0,4'
n=$(grep -c 'min_ff.* ea15e3c3 sram 0 dfstp 4' gls_sdf_sram_sample_s2b_2026-12-05/violations/md5_check.txt)
if test "$n" = 21; then echo "PASS gls_reset_folders 21 result lines, sram 0 dfstp 4"; else echo "FAIL gls_reset_folders $n result lines"; fail=1; fi
exit $fail
)
```

Expected: 10 manifest lines and 28 check lines, all PASS, and `echo $?` right after the block
prints 0.

To rebuild the layout, see "Reproducing the layout of
record" in REPRODUCE.md.
