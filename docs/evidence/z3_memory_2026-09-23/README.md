# Memory of one z3 run

The highest z3 sample is 5,177 MB at 20:46:17, and the most memory in use on the machine is 5,782 MB at 20:46:47 (ctl_rss.log). The log has six samples, one every 30 s, so the peaks between them can be higher.

ctl_rss.log is a copy of a file in the home folder dated 2026-09-23, before the run of the layout of record on 2026-10-29. It does not name the proof, and no memory cap is recorded for the run. make had ended by the last line, 20:47:18.

GUARD_MAX_MB in scripts/run/run_guarded.sh limits the size of files and not memory.
