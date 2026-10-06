# Second correction to the SRAM SPICE read evidence: memory onset of the trimmed run

Cause: in ~/scratch/sram_trim/run_trim.sh each deck started a 30 s memory sampler that stopped only when run.flag was gone,
and the next deck recreated run.flag before the old loop checked it. The t50_06 sampler therefore kept running after t50_06
ended and logged the next deck's ngspice under the t50_06 label. Earlier evidence read those samples as t50_06.

Fix: only samples inside each run's own window (first sample of that run to first sample + wall time from GNU time) are used.

| Run | Start | Wall (s) | Samples in window / after end | >= 0.75 GB | Last < 1 GB before crossing | >= 1 GB | >= 2 GB | Max sampled in window (kB) | Peak (GNU time, kB) |
|---|---|---|---|---|---|---|---|---|---|
| trimmed t50_06 | 22:51:40 | 1208 | 41 / 16 | 23:06:10 (14.5 min 1066776 kB) | 23:05:40 (14.0 min 721748 kB) | 23:06:10 (14.5 min 1066776 kB) | 23:08:40 (17.0 min 2108132 kB) | 2964900 | 2992180 |
| final f_read | 23:20:03 | 1207 | 41 / 0 | 23:34:33 (14.5 min 926760 kB) | 23:34:33 (14.5 min 926760 kB) | 23:35:03 (15.0 min 1268224 kB) | 23:37:03 (17.0 min 2115888 kB) | 2968440 | 2992444 |

Labels present in the trimmed mem.log: t50_06 t50_11. First t50_06-labelled sample after t50_06 ended: 23:12:11 683664.

Superseded: the trimmed-run values in docs/evidence/sram_trim_read_correction_2026-10-05/onset.csv and every statement below that the trimmed run's memory
stayed flat until its last half minute or near 0.68 to 0.69 GB for most of the run. Use the table above instead.

- docs/evidence/sram_trim_read_correction_2026-10-05/README.md:8: | trimmed t50_06 (.tran 50p 6n, writes then read, all nodes kept) | 1 | 1208 | 2992180 | 23:19:41 (683664 kB) | 23:06:10 (1066776 kB) |
- docs/evidence/sram_trim_read_correction_2026-10-05/README.md:13: 0.68 to 0.69 GB for most of each run and then rose to the limit within minutes. The root cause was not found and was
- docs/evidence/sram_trim_read_correction_2026-10-05/onset.csv:2: trimmed t50_06,1,1208,2992180,57,23:19:41,683664,23:06:10,1066776,2964900
- docs/DEBUG_JOURNAL.md:267: are flat and ties resolve to the first index, but 222 windows take their maximum from
- docs/DEBUG_JOURNAL.md:289: survive `SYNTH_HIERARCHY_MODE: flatten`. The port-based `set_false_path -from [get_ports rst]`
- docs/DEBUG_JOURNAL.md:684: only flattened names such as `_41345_`; the antenna diode instances carry the readable
- docs/DEBUG_JOURNAL.md:777: marked resolved. Three quantities were being conflated and **only two are real**: the
- docs/DEBUG_JOURNAL.md:1420: **Ruled out on evidence, not assumption.** The pool2->fc1 flatten order was tested
- docs/DEBUG_JOURNAL.md:1422: and was worse on every image. The model's CHW flatten is correct.
- docs/DEBUG_JOURNAL.md:1611: and 2752.09 MB across 1h40m of iteration 3 — flat, against a 5.79 GiB WSL cap
- docs/DEBUG_JOURNAL.md:1697: `SYNTH_HIERARCHY_MODE=flatten` + `SYNTH_AUTONAME=false`, while the synchroniser
- docs/DEBUG_JOURNAL.md:2042: ## D-046: a flat SPICE run of the whole SRAM macro does not fit on this laptop, 2026-10-01
- docs/DEBUG_JOURNAL.md:2044: Symptom: the SRAM ships only a TT Liberty file (LIM-01), so the plan was to measure SS and FF arcs in SPICE. ngspice-36 on the macro's PDK netlist (14,076 lines, 9,457 subcircuit instances, flattened)
- docs/DEBUG_JOURNAL.md:2076: Symptom: none expected, but no check had shown that placement, CTS, routing and the two hand-scripted ECO passes left the logic unchanged. EQY was tried first, with the synthesis netlist as gold and t

Unchanged: both runs failed with malloc at the 3 GB limit after 1208 and 1207 s with peaks 2992180 and 2992444 kB; root cause not found;
the bounded-scaling fallback stands. Source files: docs/evidence/sram_trim_read_2026-10-05/trimmed_run/ and docs/evidence/sram_trim_read_2026-10-05/final_run/ (not modified).
