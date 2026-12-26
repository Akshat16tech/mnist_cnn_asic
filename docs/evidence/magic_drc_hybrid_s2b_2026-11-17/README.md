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

## Planted-fault check, 2026-11-17

A copy of the s2b final DEF with one added net, canary_m1, a met1 wire from x 962.09 to 963.93 um at y 1026.16 um, 0.21 um above a routed met1 wire at y 1025.95 um (0.07 um edge gap at 0.14 um width). planted_def.diff shows the change.
Same script and Magic version. Result COUNT 24, all Metal1 spacing < 0.14um (met1.2), all 24 boxes inside x 961.945 to 964.090 um, y 1025.950 to 1026.220 um, on the planted and the routed wire. Exit status 0, 9:50.74, 697,952 kB.

## Rerun with input hashes, 2026-12-26

scripts/signoff/magic_drc_hybrid.sh now writes the sha256 of its five inputs to inputs.sha256: resolved.json, drc_hybrid.tcl, sky130A.magicrc, sky130A.tech and the DEF. Two runs on the DEF of record (be593eb9765b4790) with Magic 8.3.489 gave COUNT 0 and exit status 0. They took 11:14.92 with 698,084 kB peak RSS and 10:51.17 with 697,976 kB. The five input hashes and the DRC report (f58e659b5da9f6b1) are the same in both runs.

inputs_2026-12-26.sha256 and drc_violations_2026-12-26.magic.rpt are from the second run.
