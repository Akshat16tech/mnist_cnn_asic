# Artifact 03 — Constraint Efficacy Audit

**Question:** did my SDC exceptions actually bind to anything?

**Method:** grep `warning.log` from `canonical_v2` for STA object-resolution
warnings, then cross-check against the tool-written SDC
(`final/sdc/mnist_cnn_top.sdc`, md5 `87e9889c…`).

## Result

| Constraint (syn/constraints.sdc) | Objects matched | Effect | Evidence |
|---|---|---|---|
| `set_false_path -from [get_ports rst]` | 1 | rst untimed | present in written SDC |
| `set_false_path -through [get_nets {u_rst_sync/sync_ff[0]}]` | **0** | none | `[STA-0361] net not found` |
| `set_multicycle_path 4 -setup -from *u_mac*s1_weight* -to *u_mac*s3_acc*` | **0** | MAC timed single-cycle | `[STA-0471]` + `[STA-0473]` |
| `set_multicycle_path 3 -hold` (same collections) | **0** | none | `[STA-0471]` + `[STA-0473]` |

**3 of 4 exceptions bound to nothing.** The six warnings repeat at *every*
OpenROAD invocation across all 76 steps — synthesis STA, floorplan, PDN,
placement, CTS, routing, signoff.

## Corroboration

`write_sdc` emits multicycle paths when they exist. The written SDC
(identical md5 across all three historical runs) contains **neither**
multicycle path and **not** the through-false-path.

## Root cause
SYNTH_HIERARCHY_MODE: "flatten"
SYNTH_AUTONAME: false
Flattening destroys the hierarchical names (`u_rst_sync/sync_ff[0]`,
`*u_mac*s1_weight*`) that the collections were written against.

## Consequence

My 4-cycle MAC pipeline was timed as single-cycle. Reported slack
(4.909 ns worst @ max_ss_100C_1v60) is therefore **conservative, not
optimistic** — but the architectural intent was absent from the constraint
set that actually ran, and I believed three dead commands were live.

## Fix + prevention

1. Discover the real flattened names post-synthesis, rewrite the collections.
2. `scripts/sdc_assert.tcl` — `assert_nonempty` errors the flow if any
   collection is empty. The bug can no longer pass silently.
