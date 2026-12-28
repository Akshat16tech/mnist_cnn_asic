# CVC segfault on image 180 at min_ff: debug note

Status: localized to the simulator, not the design. Root cause inside CVC not yet confirmed.

## What happened

During the 15.5 ns SDF gate-level sweep (OSS CVC 7.00b, typ delay field, min_ff_n40C_1v95 SDF), image 180 ended without a RESULT line. The runner stopped the chunk as designed.

- `sim.time`: `Command terminated by signal 11` (segmentation fault)
- last line in `sim.log`: `4747504000 poll 60000`; a full run ends at 69,527 polls and time stamp 5,485,831,000, so it died about 86 % of the way through
- wall time 16:47.58, peak resident memory 199,388 kB

## What it was not

| Suspect | Evidence against |
|---|---|
| Out of memory | Peak memory 199,388 kB, close to the 199,564 to 201,088 kB of the passing confirmation runs (ledger_b12 in ledger_checks_s2b_2026-11-30), far under the 4,000,000 kB limit (ulimit -v in run_gls3.sh); no kill in the kernel log |
| Run guard or power watcher | No LIMIT line in the guard log; signal 11 is not a signal either sends |
| Another job on the machine | No other run log touched in that window |
| The SDF itself | The same 2,340 SDF annotation errors appear in every run, passing or not: 2,332 on the SRAM model, which has no specify block, and 8 recovery and removal entries on dfstp_1 and dfstp_2 (sdf_errors_by_type.txt) |
| The netlist or the image data alone | Image 180 passes at max_ss; images 1 to 179 pass at min_ff |

A logic or timing bug in the design shows up as a MISMATCH, X reads or timing violations, which the testbench reports. It cannot make the simulator itself fault.

## It repeats exactly

A rerun of image 180 at min_ff crashed the same way, with signal 11: 16:52.92 wall time, 199,532 kB (sim2.time). CVC is single-threaded and has no randomness, so the same netlist, SDF, pixels and build give the same event sequence every time. That rules out a one-off machine fault and points to a data-triggered defect in CVC.

## Where it fails

Run under gdb 12.1 (the generated `cvcsim` is not stripped):

```
Program received signal SIGSEGV, Segmentation fault.
0x0000000000aafeb7 in MIPD_226_8 ()
```

CVC names these routines `MIPD_<module id>_<element index>` (`v_asmlnk.c:1785`). They apply SDF interconnect delays at module input pins. The executable has 837 of them across 241 cell types; type 226 has five delayed inputs (elements 0, 4, 8, 14, 20), so the crash is at one input pin of a five-input standard cell.

The disassembly shows the sequence:

```
MIPD_226_8:     call  __asl_process_mipd_scalar_nchg_ev
                mov   __cur_tevp, %rcx        ; current event
                mov   0x48(%rcx), %rax        ; its next-event pointer
                mov   0x18(%rax), %rbx        ; <- faults here
                ...
                jmp   *%rbx                   ; jump to next event's code
```

The routine applies the delayed pin change, then follows the current event's next pointer to dispatch the next event. That pointer is invalid, so the event chain for that time step was corrupted before this point.

## Leads checked and dropped

1. A negative IOPATH delay. The fast-corner SDFs carry one: `clkload11` (`inv_6`, a CTS dummy load with no fanout), fall delay -5 ps at min_ff and -7 ps at max_ff, from table extrapolation at zero load. Dropped: that cell switches on every clock edge in every run, and 179 images at min_ff applied it without a crash.
2. A stale pending-event pointer. The vector version of the MIPD routine clears `mipdschd_tevs`; the scalar version has the same comment but no such line. Dropped: the compiled scheduler decides "pending" from the static event's own `trigger` flag, not from that pointer.

## Current explanation (unconfirmed)

`asl_loc_reschedule_scalar_1mipd` handles a new change on a single-bit pin while the previous delayed change is still pending. It calls `linkout_tevp`, which, when the pending event is due in the current time step, removes it from the list the dispatcher is walking (`linkout_cur_time`). If a pin's delayed change and a new change land in the same time step, the walk can be left with a bad next pointer, which matches the fault above. This needs two events on one pin to coincide to the picosecond, which fits a crash that depends on both the image data and the corner.

To confirm: a gdb run that logs every `linkout_cur_time` call with the simulation time, then name the instance and pin behind `MIPD_226_8`.

## What changed in the flow

- The crashed run folder, including the `cvcsim` that faulted, is kept as `run3_sdf_min_ff_n40C_1v95_15.5_img180_crash1`.
- Added 28 December 2026: the `cvcsim` in that folder was deleted in the disk cleanup of 28 December 2026 (group 5, 1,522 compiled simulators); the logs and inputs of the run are still there. A build of the same day that also faulted under gdb is kept in `s_gdb/img180c` and `s_gdb/img180d`, outside the repository (sha256 4e84b5a67d9920d54ea8879789d3dd9070e58e763d3a935c685c84e22246006b). No evidence file records the hash of the deleted one.
- The overnight chunk now calls the unchanged runner once per image in a loop, so one simulator fault is logged and the next image still runs. A real failure (MISMATCH, X reads, violations) is still recorded in its row.
- Image 180 at min_ff is reported as "not simulated: CVC 7.00b segfault, see this note", not as a pass.

## Related limits of this GLS, found on the way

- SRAM timing is not simulated: the SRAM model has no specify block, so every SRAM SETUP, HOLD, WIDTH and IOPATH annotation is dropped (2,332 of the 2,340 SDF errors). STA covers SRAM timing with the estimate libraries.
- CVC ignores the conditions and the delayed reference and data signals on conditional `$setuphold` checks (warnings 3153, 3154, 3155), and the SDF recovery and removal values for dfstp_1 and dfstp_2 are not annotated, because the cell model has no matching check (8 entries, sdf_errors_by_type.txt).
- CVC uses the typ field of each SDF triplet unless told otherwise. A separate check reran images 1 and 100 at max_ss with `+maxdelays` and at max_ff with `+mindelays`; all four matched with no timing violations.

## Runs stopped by hand

Image 182 at min_ff, started 23:39 on 29 Nov, was stopped by hand (signal 15) to switch to the per-image loop; it has no result row. The run of record, 30 Nov 00:08, is a MATCH. Image 181 ran twice; both runs MATCH.

## Files

- sim.time, compile.time, sim_tail.txt (last 40 lines of sim.log): the first crash, run3_sdf_min_ff_n40C_1v95_15.5_img180_crash1.
- sim2.time: the second crash, run3_sdf_min_ff_n40C_1v95_15.5_img180.
- cmds.gdb, gdb.out: the gdb run that stopped in MIPD_226_8.
- sdf_errors_by_type.txt: the SDF annotation errors and warnings of the first crash, by code, check and cell.
