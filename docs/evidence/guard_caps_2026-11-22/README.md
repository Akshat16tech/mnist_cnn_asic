# Run guard caps

scripts/run/run_guarded.sh takes two optional caps, off by default: GUARD_MAX_S (wall time) and
GUARD_MAX_MB on the files or folders in GUARD_WATCH (default the run output). Each is checked every
20 s; on a breach the guard logs LIMIT and kills the process group.

| Test | Cap | Result |
|---|---|---|
| writer at 1 MB/s (guard_gt_size.log) | 5 MB on its output file | killed at 20 MB, about 20 s after the cap |
| sleep 600 (guard_gt_time.log) | 30 s | killed after about 40 s |
