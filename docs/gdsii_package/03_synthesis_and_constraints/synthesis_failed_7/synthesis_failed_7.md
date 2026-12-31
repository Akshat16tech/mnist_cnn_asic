# Synthesis and constraints, failed 7: Three of four SDC exceptions matched nothing for an entire run

Entry:    three of four SDC exceptions matched nothing (docs/DECISIONS.md), classed major failure
Date:     as in the record
Record:   docs/DECISIONS.md, entry REF-02, quoted below (other entries named in [brackets])
Final:    synthesis_passed

## Result
`canonical_v2/warning.log`, one full 75-step run: ``` [STA-0361] net 'u_rst_sync/sync_ff[0]' not found. x26 [STA-0471] no valid objects specified for -from. x52 [STA-0473] no valid objects specified for -to. x52 [STA-0472] no valid objects specified for -through x26 ``` Three of the four bound to zero objects, warned at every OpenROAD invocation across all 75 steps, and nothing failed.

## Cause
`set_false_path -through u_rst_sync/sync_ff[0]` used a hierarchical name destroyed by `SYNTH_HIERARCHY_MODE=flatten`. The two `set_multicycle_path` exceptions described a path from `s1_weight` to `s3_acc` that does not exist: `rtl/mac/mac_unit.v` has two register stages between them, so no path both starts at one and ends at the other.

## Change
Exceptions removed. `scripts/sdc_assert.tcl` added, defining `assert_nonempty`, which raises a Tcl error when a collection resolves to zero objects. Every constraint that must bind is now gated.

## Full entry from the record

What I assumed. The v1 SDC's four timing exceptions were constraining the
design.

What the logs say. `canonical_v2/warning.log`, one full 75-step run:
```
[STA-0361] net 'u_rst_sync/sync_ff[0]' not found. x26
[STA-0471] no valid objects specified for -from. x52
[STA-0473] no valid objects specified for -to. x52
[STA-0472] no valid objects specified for -through x26
```

Three of the four bound to zero objects, warned at every OpenROAD invocation
across all 75 steps, and nothing failed.

Why. `set_false_path -through u_rst_sync/sync_ff[0]` used a hierarchical
name destroyed by `SYNTH_HIERARCHY_MODE=flatten`. The two
`set_multicycle_path` exceptions described a path from `s1_weight` to `s3_acc`
that does not exist: `rtl/mac/mac_unit.v` has two register stages between them,
so no path both starts at one and ends at the other.

Consequence. `canonical_v2`'s `+4.909 ns` worst setup slack was measured
with those exceptions present and contributing nothing. Removing them cannot
move timing, which is how I know the number was not propped up by them.

What changed. Exceptions removed. `scripts/sdc_assert.tcl` added, defining
`assert_nonempty`, which raises a Tcl error when a collection resolves to zero
objects. Every constraint that must bind is now gated. (Later, a0fe418 moved
`assert_nonempty` into syn/constraints.sdc and deleted `scripts/sdc_assert.tcl`,
because OpenSTA's `read_sdc` leaves `[info script]` empty, so the SDC could not
find a sourced file by relative path.)

## Files

tool.png   real warning lines of canonical_v2 and their counts per file
plot.svg   warning counts per log file of canonical_v2
plot.png   same plot, 300 dpi

Counts from warning.log. flow.log and each of the 26 step logs repeat the same lines; added together they give 78 and 156.

## Source

| file | taken from | sha256 |
|---|---|---|
| plot.svg | drawn from archive count file collect12c_2026-12-30.txt (canonical_v2.tar, sha 1937d31730b41c3b), values: 1/2/1/2 per step log, 26/52/26/52 warning.log, 78/156/78/156 all logs | bda8d9eae279c8a4 |
| warning.log | run archive canonical_v2.tar, member canonical_v2/warning.log; counts from every .log member of the tar | tar 1937d31730b41c3b |
| record entry text | repo at 3a3fd70: docs/DECISIONS.md | 182c321d3d1a4777 |
