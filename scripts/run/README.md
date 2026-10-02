# Guarded long runs (WSL on a Windows laptop)

    run_guarded.sh NAME LOGDIR WATCHER -- command [args...]

Refuses to launch (exit 2) unless:
- Windows reports AC power (PowerLineStatus Online) and the AC lid action is do-nothing (LIDACTION AC index 0x00000000);
- keepawake.ps1 starts in Windows and logs "keep-awake ON" with a nonzero previous state within 15 s.

During the run, keepawake.ps1 holds SetThreadExecutionState(ES_CONTINUOUS | ES_SYSTEM_REQUIRED) while a flag file exists in Windows %TEMP%. The command runs in its own process group; the PGID is written to LOGDIR/pgid_NAME. WATCHER is started as "bash WATCHER PGID LOGFILE". When the group ends, or the guard itself exits, the flag is removed and the keep-awake is released.

Stopping a run: kill the recorded process group, kill -- -$(cat LOGDIR/pgid_NAME). Never kill by process name. A command started under timeout runs in its own process group inside the same session, so the group kill misses it; also stop every group in the session: for g in $(ps -s PGID -o pgid= | sort -u); do kill -- -$g; done.

Limit: system-required blocks idle sleep only. An explicit sleep (Start > Sleep, or a SetSuspendState call from another program) still suspends the machine.

Why it exists: on 2026-10-01 at 00:56:56 Windows suspended mid-run (event 187, Application API) and stopped a multi-day gate-level simulation.

## power_watch.sh

    power_watch.sh PGID LOG CSV=PATTERN [CSV=PATTERN ...]

Runs beside a sharded run (process group PGID). Each CSV=PATTERN pair is one shard: the shard's result CSV, and a string that appears only in that shard's command lines (for example its build directory). Every POLL seconds (default 30) it reads Windows power and charge.

- AC lost, or charge below LOW (default 30 %): logs a warning (and sends it to open terminals with wall), then stops each shard as soon as its CSV gains a row, so no finished image is lost and the run resumes from the CSVs.
- AC back before a shard's image finishes: disarms; the run continues.
- On battery below CRIT (default 15 %): stops the whole group at once.

Stopping is TERM to the shard's processes, then KILL after GRACE seconds (default 30). Run it from a copy outside the repository: bash reads a script while it runs, so editing the original would corrupt a live watcher. Tested on a two-shard dummy run (stop, disarm and critical paths) before first use.
