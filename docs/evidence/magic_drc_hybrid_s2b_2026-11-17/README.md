# Hybrid Magic DRC of the s2b layout

Input: pnr/openlane/runs/p119_final_t1550_s2b/final/def/mnist_cnn_top.def (sha256 be593eb9765b4790), MAGIC_DRC_USE_GDS 0. Standard cells come from the full .mag views and the SRAM macros from LEF.
Scripts: scripts/magic_drc_hybrid.sh 633af95c and scripts/magic/drc_hybrid.tcl d7df3caf, unchanged since 73f5020.
Magic 8.3 revision 489.

| Run | Result | Exit status | Wall time | Peak RSS |
|---|---|---|---|---|
| 2026-10-30 | COUNT 0 | not logged | 10:32 (guard log) | 684 MB (watch log) |
| 2026-11-17 | COUNT 0 | 0 | 12:08.95 | 698,044 kB |

The 2026-11-17 run was started under /usr/bin/time -v through scripts/run/run_guarded.sh (time_v.txt).
An earlier start the same day without the timer was stopped and is not used.
views/ and the .mag outputs are not committed; their sha256 are in EXTERNAL.txt.
