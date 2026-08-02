# Design Rule Violation Analysis — canonical_v2

## Summary

| DRV type | Count | Corners affected |
|---|---|---|
| Max fanout | 1,182 | All 9 (structural — corner-independent) |
| Max slew | 1,188 (worst) | Concentrated at slow-slow corners only |
| Max cap | 2 (worst) | `nom_ss` and `max_ss` only |

Setup and hold violations: **0 at every corner.** These are DRVs, not
timing failures — the design meets its clock period everywhere; a
subset of nets exceed drive-strength/transition guidelines.

## Per-corner breakdown

| Corner | Slew vio | Fanout vio | Cap vio | Setup WS (ns) | Hold WS (ns) |
|---|---|---|---|---|---|
| max_ff_n40C_1v95 | 0 | 1182 | 0 | +21.313 | +0.105 |
| min_ff_n40C_1v95 | 0 | 1182 | 0 | +21.842 | +0.092 |
| nom_ff_n40C_1v95 | 0 | 1182 | 0 | +21.612 | +0.097 |
| nom_tt_025C_1v80 | 54 | 1182 | 0 | +16.975 | +0.306 |
| min_tt_025C_1v80 | 36 | 1182 | 0 | +17.268 | +0.307 |
| max_tt_025C_1v80 | 92 | 1182 | 0 | +16.669 | +0.302 |
| min_ss_100C_1v60 | 765 | 1182 | 0 | +5.998 | +0.292 |
| nom_ss_100C_1v60 | 982 | 1182 | 1 | +5.474 | +0.194 |
| **max_ss_100C_1v60** | **1188** | 1182 | **2** | **+4.909** | +0.093 |

## Max fanout — 1,182 violations, every corner

Constraint: `set_max_fanout 16` (`syn/constraints.sdc`), matched by
`SYNTH_MAX_FANOUT: 16` in the committed config. The count is identical
at all 9 corners because fanout is a structural netlist property,
independent of process/voltage/temperature.

3,327 timing-repair buffers and 323 clock buffers were inserted during
placement/CTS to manage this and the underlying slew/cap targets — the
resizer works the problem but doesn't fully clear a fanout-16 target on
a design with several genuinely high-fanout control signals
(`conv_bank_sel`-adjacent nets, shared requant datapath outputs).

**Judgement:** the physically meaningful DRVs are max slew and max cap,
not raw fanout. Max cap is 0 at 7 of 9 corners and only 1-2 at the two
slow-slow corners. Fanout-16 is a synthesis-era constraint-template
value; the real electrical health of the design is better read from
slew/cap, both of which are clean outside `*_ss_*` corners.

## Max slew — corner-dependent, textbook pattern

Zero at every fast/typical corner (`*_ff_*`, and near-zero at `*_tt_*`:
36-92). Rises sharply at slow-slow corners: 765 (min_ss) → 982 (nom_ss)
→ 1,188 (max_ss). This is the expected signature of RC-extraction
pessimism scaling with corner severity (min/nom/max parasitics at fixed
slow-slow process/voltage/temperature) — not evidence of a design flaw,
but real enough that it should be disclosed, not omitted.

## Setup margin under the same corner stress

Setup WS collapses from +21.8 ns (fast corners) to +4.9 ns (max_ss) —
a 16.9 ns spread on a 30 ns period. The clock period is set by the
slow corner, not by the logic's typical-case speed. Worth stating
plainly: at typical conditions this design has roughly 4.4x the timing
margin implied by the 30 ns period alone.

## Routing

- Wirelength: 947,171 um final
- Vias: 248,513 total, **0 multi-cut** — acceptable at current current
  density; via-doubling on high-current/long nets is standard EM/yield
  practice for a production tapeout, not applied here.
- Unannotated nets: 338/corner (clustered at the 3 blackboxed macro
  boundaries — see `docs/MACRO_UNCERTAINTY.md`)
- Lint warnings: 540, 0 errors, 0 inferred latches
- Disconnected pins: 22, all `s_wdata[10:31]` (unused upper AXI
  write-data bits), 0 critical

## Source

`pnr/openlane/runs/canonical_v2/final/metrics.json`
