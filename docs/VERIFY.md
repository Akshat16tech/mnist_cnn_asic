# Checking the headline numbers

Each row is a number from the README, the file the tool wrote it to, and the line
to look for. Paths are under docs/evidence. The block at the end checks every row in
a few seconds from a clone; it reads files only.

| Claim | File | Line to find | Made by |
|---|---|---|---|
| Setup +0.7534 ns at max_ss | sta_est_9corner_s2b_2026-10-30/est_v3b/max_ss_100C_1v60.log | `worst slack 0.7534` | est_v3b/max_ss_100C_1v60.tcl with est_v3b/common.tcl, OpenSTA |
| Hold +0.0643 ns at max_ff | sta_est_9corner_s2b_2026-10-30/est_v3b/max_ff_n40C_1v95.log | `worst slack 0.0643` | est_v3b/max_ff_n40C_1v95.tcl |
| Zero setup at 14.7466 ns, max_ss, reg to reg | period_sweep_s2b_2026-11-19/README.md | `max_ss_100C_1v60 \| reg2reg \| 14.7466` | the sweep SDCs in down/ |
| 615 antenna diodes | drc_record_s2b_2026-11-20/diode_counts.txt | `615 pnr/openlane/runs/p119_final_t1550_s2b/final/def/mnist_cnn_top.def` | a count of diode cells in the final DEF |
| LVS, 24,468 devices on both sides | lvs_transistor_s2b_2026-11-20/run/lvs4b.log.txt | `Circuit 1 contains 24468 devices, Circuit 2 contains 24468 devices.` | lvs4b.sh, Magic 8.3.489 extraction and Netgen |
| Static IR 2.00 mV on VSS, 210 core-edge strap-end sources, ff 1.95 V, run 2 of 3 | ir_em_s2b_210_2026-11-28/ir_edge210_r2.log | `Worstcase IR drop: 2.00e-03 V` | ir_edge210_r2.tcl, OpenROAD PSM |
| 347,627 clocks, 5.3882 ms, 221.77 uJ, 41.159 mW | activity_power_s2b_2026-11-18/run_g10sdf.out | `start to done 347627 clocks = 5.3882 ms; energy 221.77 uJ per inference; average 41.159 mW` | power/energy2.py on the SDF simulation of image 0 |
| 99.03 % on 10,000 images, FP32 and INT8 | accuracy_fp32_10k_2026-10-28/summary.txt | `FP32 correct 9903 / 10000 = 99.03 %` and `INT8 golden correct 9903 / 10000` | fp32_eval_v1.py |
| 2,810 hold cells | hold_attribution_s2b_2026-11-20/hold_class.txt | `hold paths 2810` | hold_class.py on the final netlist |
| SDF gate-level simulation, 50 of 50 at max_ss | gls_sdf_50img_s2b_2026-11-23/run_smoke.out and run_full.out | 1 and 49 lines with ` MATCH ` | v11b.sh and run_gls3.sh, OSS-CVC, about 22 min per image |
| Equivalence, 6,092 of 6,092 checks proven | equiv_casesplit2_1454_1462_s2b_2026-11-24/README.md | `With check 1452, all 6,092 RTL-to-synthesis checks are proven.` | case_split2.py, Yosys and ABC |

Seven of these folders carry a MANIFEST.sha256; the block checks those first, so an
edited result file shows up as a failed hash before its line is read.

```bash
cd docs/evidence
for d in sta_est_9corner_s2b_2026-10-30 drc_record_s2b_2026-11-20 lvs_transistor_s2b_2026-11-20 ir_em_s2b_2026-10-30 accuracy_fp32_10k_2026-10-28 hold_attribution_s2b_2026-11-20 ir_em_s2b_210_2026-11-28; do
  if (cd $d && sha256sum -c --quiet MANIFEST.sha256); then echo "PASS manifest $d"; else echo "FAIL manifest $d"; fi
done
k(){ if grep -qF -- "$3" "$2"; then echo "PASS $1"; else echo "FAIL $1"; fi; }
k setup sta_est_9corner_s2b_2026-10-30/est_v3b/max_ss_100C_1v60.log 'worst slack 0.7534'
k hold sta_est_9corner_s2b_2026-10-30/est_v3b/max_ff_n40C_1v95.log 'worst slack 0.0643'
k period period_sweep_s2b_2026-11-19/README.md '| max_ss_100C_1v60 | reg2reg | 14.7466 |'
k diodes drc_record_s2b_2026-11-20/diode_counts.txt '615 pnr/openlane/runs/p119_final_t1550_s2b/final/def/mnist_cnn_top.def'
k lvs lvs_transistor_s2b_2026-11-20/run/lvs4b.log.txt 'Circuit 1 contains 24468 devices, Circuit 2 contains 24468 devices.'
k ir ir_em_s2b_210_2026-11-28/ir_edge210_r2.log 'Worstcase IR drop: 2.00e-03 V'
k power activity_power_s2b_2026-11-18/run_g10sdf.out 'start to done 347627 clocks = 5.3882 ms; energy 221.77 uJ per inference; average 41.159 mW'
k fp32 accuracy_fp32_10k_2026-10-28/summary.txt 'FP32 correct 9903 / 10000 = 99.03 %'
k int8 accuracy_fp32_10k_2026-10-28/summary.txt 'INT8 golden correct 9903 / 10000'
k hold_cells hold_attribution_s2b_2026-11-20/hold_class.txt 'hold paths 2810'
k equivalence equiv_casesplit2_1454_1462_s2b_2026-11-24/README.md 'all 6,092 RTL-to-synthesis checks are proven'
n=$(( $(grep -c ' MATCH ' gls_sdf_50img_s2b_2026-11-23/run_smoke.out) + $(grep -c ' MATCH ' gls_sdf_50img_s2b_2026-11-23/run_full.out) ))
if test "$n" = 50; then echo "PASS gls 50 MATCH"; else echo "FAIL gls $n MATCH"; fi
```

Expected: 7 manifest lines and 12 check lines, all PASS.

To rebuild the layout itself rather than read its records, see "Rebuilding the s2b
layout of record" in REPRODUCE.md.
