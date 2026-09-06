# MNIST CNN Accelerator — Physical Design Findings

**Design:** `mnist_cnn_top` | **PDK:** sky130A (volare `0fe599b2`) | **Flow:** OpenLane 2.3.10, Classic
**Scope:** 28 run directories, forensic analysis only — no runs launched for this investigation.
**Date:** 2026-08-30

---

## What this document does not establish

Stated first, because it bounds everything below.

- **There is no routed design.** No run containing 9 OpenRAM SRAM macros has completed detailed
  routing. There is no GDS, no signoff, no LVS-clean layout for the current floorplan.
- **The routing failure cause is undetermined.** Seven candidate mechanisms were tested against
  on-disk evidence and eliminated. The remaining difference between routing and non-routing
  configurations has two terms that move together and were not separated.
- **The nine converged runs used a superseded macro configuration** (3 macros, empty abstracts
  replaced later at commit `9e03001`). They demonstrate the flow works; they do not demonstrate
  the current design works.

---

## 1. Routing failure: what was measured

### 1.1 The failing run

`RUN_2026-08-29_00-51-54` — the perimeter macro arrangement (commit `b7948c6`).

Global routing succeeded completely:

    Layer      Resource     Demand    Usage     Max H / Max V / Total Overflow
    met1         914381     260736    28.52%          0 /  0 /  0
    met2         862851     268794    31.15%          0 /  0 /  0
    met3         552456     137114    24.82%          0 /  0 /  0
    met4         243942      57864    23.72%          0 /  0 /  0
    met5          54821      11518    21.01%          0 /  0 /  0
    Total       2628451     736026    28.00%          0 /  0 /  0
    [INFO GRT-0018] Total wirelength: 6102953 um

This confirms the perimeter arrangement's stated result: GRT overflow 301158 -> 0,
wirelength 12.23M -> 6.10M um. **Congestion is solved.**

Detailed routing then failed to converge. Violation trajectory:

    iteration 3:  276,724 violations   (2h40m)
    iteration 4:  269,039 violations   (2h32m)   delta -7,685
    iteration 5:  267,885 @ 30%        (killed)  delta -1,154 partial

At -7,685 per iteration and decaying, reaching zero from 269,039 requires ~35 further
iterations, ~90 hours, with the improvement rate already halving. The process was
terminated at 11:03 after 9.5 hours. Peak memory 3.7 GB; `dmesg` shows no OOM kill.
Termination was manual, and correct — the run was not converging.

### 1.2 Violation composition

    Viol/Layer     mcon    met1     via    met2   via2    met3   via3   met4   met5
    Cut Spacing      72       0      16       0    275       0      0      0      0
    Metal Spacing     0   11410       0   12531      0    3900      0    514     42
    Min Hole          0       7       0       0      0       0      0      0      0
    Recheck           0      16       0      18      0       9      0      1      0
    Short             0  150943     232   73140     28   12188     20   3621     56

**240,000 of 269,039 violations (89%) are shorts**, 93% of those on met1/met2.
Against 35,111 nets that is **6.8 shorts per net** — a uniform, design-wide failure,
not a localized one. Any candidate mechanism must account for that uniformity.

---

## 2. Seven refuted mechanisms

Each hypothesis is paired with the on-disk artifact that killed it. All were tested
read-only; none cost a run.

| # | Hypothesis | Discriminating evidence | Result |
|---|---|---|---|
| 1 | SRAM LEF has no obstructions; DRT routes through macro interiors | `sky130_sram_1kbyte_1rw1r_8x1024_8.lef` | **Refuted.** `OBS` declares full-plate `RECT 0.62 0.62 454.68 445.84` on met1 AND met2, against `SIZE 455.3 BY 446.46`. Both layers fully blocked. |
| 2 | `MACROS` is null, so no placement blockages are created | `resolved.json`: `MACROS: null`, `EXTRA_LEFS` set | **Not causal.** Configuration is unconventional (macros loaded via `EXTRA_LEFS` + `Odb.ManualGlobalPlacement`), but hypothesis 3 shows placement is correct regardless. |
| 3 | Standard cells placed on top of macros | `33-openroad-detailedplacement/mnist_cnn_top.def`, origin-in-bbox test | **Refuted.** 0 of 31,082 standard cells fall inside any of the 9 macro footprints. |
| 4 | PDN straps cross macros on blocked met1/met2 | Same DEF, `SPECIALNETS` section | **Refuted.** 0 met1/met2 special-net segments start inside a macro footprint, despite `PDN_CONNECT_MACROS_TO_GRID: true` and `PDN_OBSTRUCTIONS: null`. |
| 5 | Antenna diode density (57,298 diodes, 36% of instances) | `forensics/ledger.csv` cross-tab, 9 converged runs | **Refuted.** All 9 runs that converged DRT to zero DRC ran with `RUN_HEURISTIC_DIODE_INSERTION: True`. |
| 6 | Tap cell density (67,034 taps, `FP_TAPCELL_DIST: 7` vs sky130 default 13) | Same cross-tab | **Refuted as cause.** All 9 converged runs used `FP_TAPCELL_DIST: 7`. Count is fully explained by arithmetic (2200 um / 7 um ~= 314 columns x ~213 rows ~= 67,000) but is not the routing failure. |
| 7 | GRT emitted guides through macro-blocked regions | `43-openroad-resizertimingpostgrt/after_grt.guide` vs macro bboxes | **Refuted.** 16 of 225,768 met1 guides and 34 of 97,569 met2 guides fall inside a macro footprint — 0.0%. GRT respected the obstructions. |

Two additional observations raised during the investigation and withdrawn:

- `[INFO DRT-0349] Number of macros: 442` — this is DRT's count of LEF cell *masters*
  (the sky130_fd_sc_hd library plus the SRAM), not instances. Benign.
- Instance count discrepancy (DRT reads 162,517 vs metric 159,571) — difference is 2,946
  physical-only cells binned separately by the metrics classifier. Not a different design.

---

## 3. The measured difference

Ten runs reached detailed routing. Nine converged; one did not.

| run | die mm² | macros | insts | util (reported) | initial DRC | DRT iters |
|---|---|---|---|---|---|---|
| canonical_v2 | 1.754 | 3 | 82,636 | 0.361 | 30,648 | 7 -> 0 |
| antenna_fix_attempt | 1.754 | 3 | 82,636 | 0.361 | 30,648 | 7 -> 0 |
| baseline_v3 | 2.250 | 3 | 79,661 | 0.436 | 12,450 | 6 -> 0 |
| baseline_v3b | 2.250 | 3 | 78,585 | 0.436 | 12,894 | 6 -> 0 |
| canonical_v3_postfix | 2.250 | 3 | 78,870 | 0.437 | 13,336 | 6 -> 0 |
| canonical_v3_zerofix | 2.250 | 3 | 78,870 | 0.437 | 13,336 | 6 -> 0 |
| canonical_v4_restore | 3.028 | 3 | 105,440 | 0.343 | 32,882 | 8 -> 0 |
| canonical_v5_iodelay | 3.028 | 3 | 105,632 | 0.343 | 32,546 | 9 -> 0 |
| canonical_v6_rszcorners | 3.028 | 3 | 105,632 | 0.343 | 32,546 | 9 -> 0 |
| **RUN_2026-08-29_00-51-54** | **4.840** | **9** | **159,571** | **0.527** | **~300,000** | **did not converge** |

### 3.1 Scaling rules out population-based causes

Against `canonical_v5_iodelay`:

    instances:     105,632 -> 159,571   =  1.51x
    initial DRC:    32,546 -> ~300,000  =  9.2x

Violations scaled ~6x faster than instance count. No mechanism proportional to cell
population (diodes, taps, buffer count) produces that ratio. This is consistent with
the refutations of hypotheses 5 and 6.

### 3.2 Macro-blocked layer fraction

Each SRAM blocks met1 and met2 across 455.3 x 446.46 um = 0.2033 mm².

    3 macros:  0.610 mm² of 3.028 mm² die  =  20.1% blocked on met1/met2
    9 macros:  1.829 mm² of 4.840 mm² die  =  37.8% blocked on met1/met2

Nearly double the die area with two of five routing layers unavailable.

### 3.3 Effective standard-cell utilization

**Derived, not measured.** The reported `design__instance__utilization` is computed
against core area, which includes macro footprints. Standard cells cannot use that area.
Correcting for it:

    RUN_08-29:      0.527 x 4.568 mm² / (4.840 - 1.829) mm²  =  0.80
    canonical_v5:   0.343 x 2.968 mm² / (3.028 - 0.610) mm²  =  0.42

*Caveat: this assumes `design__instance__utilization` uses core area as its denominator
and that macro area subtracts cleanly. The OpenLane metric definition was not verified
in source. The magnitude is uncertain; the direction — roughly a doubling — is not.*

### 3.4 What this supports and what it does not

**Supported:** the design routes at 3 macros / ~20% blocked / ~0.42 effective utilization,
and does not route at 9 macros / ~38% blocked / ~0.80 effective utilization.

**Not established:** which term is causal. Macro-blocked fraction and effective
utilization move together across every available run. No run in the set varies one while
holding the other. A larger-die probe was considered and rejected — it would move both
variables simultaneously and could not attribute the result.

---

## 4. Corner-scoped checker masking

Independent of the routing failure, and the more transferable finding.

### 4.1 The observation

Five runs in the same configuration family, ranked by hold slack:

| run | hold WS (ns) | worst corner | hold violations | verdict |
|---|---|---|---|---|
| canonical_v4_restore | -0.5356 | max_ss_100C_1v60 | 24 | **PASS** |
| canonical_v3_zerofix | -0.3782 | max_ss_100C_1v60 | 21 | **PASS** |
| baseline_v3b | -0.1596 | max_ss_100C_1v60 | 1 | **PASS** |
| canonical_v5_iodelay | -0.0837 | max_tt_025C_1v80 | 3 | FAIL (deferred) |
| canonical_v6_rszcorners | -0.0837 | max_tt_025C_1v80 | 3 | FAIL (deferred) |

The ordering is inverted. Runs with 24 and 21 hold violations passed; runs with 3 failed.
No design mechanism produces that.

### 4.2 The mechanism, traced to source

`openlane/steps/checker.py`:

- **line 486-487** — `TimingViolations.get_corner_wildcards()` reads the per-checker
  variable first, falling back to `TIMING_VIOLATION_CORNERS` only if the per-checker
  value is falsy.
- **line 474-479** — the per-checker name is generated by rewriting
  `TIMING_VIOLATION_CORNERS` -> `<TYPE>_VIOLATION_CORNERS`.
- **line 537** — the comparison is per corner:
  `metrics[f"{basename}:{corner}"] > threshold`. The bare aggregate metric is never tested.
- **line 545-546** — violations at matched corners raise; violations at unmatched corners
  become warnings only.
- **line 447** — `['']` is documented as the wildcard matching **no** corners.

In `canonical_v4_restore`:

    HOLD_VIOLATION_CORNERS      = None        -> falls through
    TIMING_VIOLATION_CORNERS    = ['*tt*']    -> matches 3 of 9 corners

Per-corner hold violations at the checker step:

    max_ff_n40C_1v95   0        min_ff_n40C_1v95   0
    max_ss_100C_1v60  24        min_ss_100C_1v60   0
    max_tt_025C_1v80   0        min_tt_025C_1v80   0
    nom_ff_n40C_1v95   0        nom_ss_100C_1v60   0
                                nom_tt_025C_1v80   0

All 24 violations sit at `max_ss_100C_1v60`, which `*tt*` does not match. In scope: 0.
The run passed on corner selection, not on the design. **This PASS is void.**

### 4.3 A second, stricter case

    MAX_SLEW_VIOLATION_CORNERS  = ['']   (OpenLane default, absent from project config)
    MAX_CAP_VIOLATION_CORNERS   = ['']   (same)

`['']` is a non-empty list, so the `or` fallback does not fire. The empty wildcard matches
nothing. `canonical_v4_restore` carries **998 max-transition violations** behind a gate
that is off at every corner. This pattern appears in **23 of 28 runs** and was inherited
from the shipped default, not set in project config.

### 4.4 Cross-run result

All 28 runs audited. Four runs are labeled PASS:

| run | masked checkers | nonzero metrics behind a disarmed gate |
|---|---|---|
| baseline_v3b | Hold, **Setup** | LintWarnings, MaxSlew, WireLength |
| canonical_v3_zerofix | Hold | LintWarnings, MaxSlew, WireLength |
| canonical_v4_restore | Hold | LintWarnings, MaxSlew, WireLength |
| **canonical_v2** | **none** | LintWarnings, MaxCap, MaxSlew, WireLength |

`canonical_v2` is the only PASS with zero masked checkers: hold WS +0.0918 ns at
`min_ff_n40C_1v95`, 9 corners evaluated, 0 violations, 0 hold buffers, tr_drc 0, LVS 0.
It survives scrutiny. The other three passed on corner selection.

`canonical_v6_rszcorners` widened `TIMING_VIOLATION_CORNERS` to `['*tt*','*ss*','*ff*']`
and failed with 7 violations across 3 corners — the most complete hold measurement in the
set. Its per-corner vector is identical to `canonical_v5_iodelay`, which gated on `*tt*`
only and also failed. Both runs failed on violations they genuinely detected.

---

## 5. Tooling

Two scripts, `forensics/`, stdlib-only except where noted.

### `run_ledger.py`

One CSV row per run: geometry, cells, per-corner timing with the worst corner named,
DRC/LVS, wirelength, and termination cause. 129 columns across 28 runs.

Termination is derived from the presence or absence of `state_out.json` in numbered step
directories, **not** from `error.log`. `Step.start()` writes `state_in.json` before `run()`
and `state_out.json` after, so a step that raised — including a `DeferredStepError` from a
checker — leaves a directory with no output state. Two runs in this project stopped at the
hold checker with no error log written; both were correctly classified as `deferred_only`,
meaning the flow continued past the failure to completion.

Taxonomy: `completed`, `hard_stop`, `deferred_only`, `deferred_then_hard`, `no_steps`.

A `sta_corners` column counts distinct corners each run actually produced metrics for.
**Ten of 28 runs computed timing at exactly one corner** (`nom_tt_025C_1v80`); their hold
numbers do not constitute a hold result.

### `checker_audit.py`

Introspects every registered `MetricChecker`, resolves the threshold each one actually
uses, and emits a verdict per checker against a run's `resolved.json` and on-disk metrics.

Verdicts: `GATES`, `GATES-NARROWLY`, `GATES-CORNER-SCOPED`, `REPORTS-ONLY`, `NO-CHECKER`,
`UNKNOWN`. The `masked` column flags the case where the worst out-of-scope corner exceeds
the threshold while the worst in-scope corner does not.

### 5.1 The tool caught its own false verdicts

Recorded because the correction history is the point.

**v1 bug — permissive default.** `TIMING_VIOLATION_CORNERS` is `List[str]`. v1's type
classifier did not recognise it and fell through to `REPORTS-ONLY`. That verdict looks
like a measurement and is not: it asserts the checker is disarmed when the tool has
determined nothing. v1 is preserved at `forensics/checker_audit_v1.py.bak`.

**v1 bug — inferred threshold.** `Checker.WireLength` declares `config_vars =
[ERROR_ON_LONG_WIRE]` (bool) but overrides `get_threshold()` to return
`WIRE_LENGTH_THRESHOLD`, a PDK variable not in `config_vars`. v1 assumed bool implies
threshold 0 and reported `would_fire=YES` on a run that legitimately passed.
Actual value: `None` — the check is skipped entirely (checker.py line 108), and the
2987.94 um max wire is unchecked, not passing.

**v2 fix.** v2 calls the checker's real `get_threshold()` through a config shim backed by
the run's own `resolved.json`, and reports `UNKNOWN` when that call fails. `UNKNOWN` and
`REPORTS-ONLY` represent the same amount of ignorance; only one of them looks like a
finding.

**v2 regression — restrictive default.** The first v2 dropped the arming-bool check, so
`ERROR_ON_LINTER_WARNINGS: False` reported as `GATES` with `would_fire=YES` on 455
warnings. Fixed; the mirror image of the v1 bug.

**v2 regression — wrong variable.** v2 initially picked whichever `List[str]` appeared
first in `config_vars`, reporting `*tt*` for the DRV checkers. Source shows
`get_corner_variable()` generates a per-checker name that takes precedence.
`MAX_SLEW_VIOLATION_CORNERS = ['']` does not fall through to `['*tt*']` because `['']`
is truthy. Fixed by resolving the variable chain the way `get_corner_wildcards()` does.

**Final state:** 28 runs audited, **0 UNKNOWN**. Every checker in every run resolves to a
verdict traceable to a config value and a source line.

The general failure was not skipping a read. It was selecting the most plausible candidate
from an ambiguous set and reporting it as a finding instead of a hypothesis. The rule that
catches it: *when more than one mechanism fits the evidence, name the alternatives and the
file that separates them before stating a conclusion.*

---

## 6. Configuration inventory

Selected values from `pnr/openlane/config.json` and the current run's `resolved.json`.

| variable | value | note |
|---|---|---|
| `CLOCK_PERIOD` | 30 ns | 27 of 28 runs; `sweep_32ns` is the only other point |
| `STA_CORNERS` | 9 corners | full min/nom/max x tt/ss/ff |
| `TIMING_VIOLATION_CORNERS` | `['*tt*']` | project-set; gates on 3 of 9 corners |
| `HOLD_VIOLATION_CORNERS` | `['*tt*']` | added after the canonical runs; equals the fallback, so behavior is unchanged |
| `MAX_SLEW_VIOLATION_CORNERS` | `['']` | OpenLane default, not project-set; gate off at all corners |
| `MAX_CAP_VIOLATION_CORNERS` | `['']` | same |
| `WIRE_LENGTH_THRESHOLD` | `None` | wire-length check skipped |
| `ERROR_ON_LINTER_WARNINGS` | `False` | 455 warnings ungated |
| `RSZ_CORNERS` | `['max_tt','max_ss','max_ff']` | resizer optimizes at max-RC corners |
| `FP_TAPCELL_DIST` | 7 um | vs sky130 default 13; accounts for 67,034 taps |
| `RUN_HEURISTIC_DIODE_INSERTION` | `True` | 57,273 diodes inserted at step 42 |
| `RUN_ANTENNA_REPAIR` | `False` | diodes inserted without antenna-ratio checking |
| `DIODE_ON_PORTS` | `'in'` | 25 diodes at step 41 |
| `PDN_OBSTRUCTIONS` | `None` | not causal (hypothesis 4) |

Note on `FP_TAPCELL_DIST` and diode insertion: both are unconventional and inflate
instance count (124,332 of 159,571 instances are taps and diodes; logic is 30,581 cells,
19%). Neither causes the routing failure — all nine converged runs used identical
settings — but both are worth revisiting for area.

### 6.1 Run inventory caveat

The 28 runs span at least two distinct configurations, separated by the commit that added
`HOLD_VIOLATION_CORNERS` and `RSZ_CORNERS`: 14 runs pre-change, 13 post-change, 1 unique
(`canonical_v6_rszcorners`). Cross-group metric comparisons are not controlled.

Six runs are duplicate pairs with bit-identical setup and hold slack:
(`RUN_2026-08-06_13-49-45`, `golden_v1`), (`RUN_2026-08-27_13-18-13`, `RUN_2026-08-28_13-01-44`),
(`antenna_fix_attempt`, `canonical_v2`), (`canonical_v3_postfix`, `canonical_v3_zerofix`),
(`sram_v6`, `sram_v8`). Twelve directories, six distinct results.

`archive/killed_area0_run` and `archive/killed_delay3_run` both stop at `yosys-synthesis`.
Manual termination and a tool failure leave the identical filesystem signature; these two
cannot be distinguished from disk and should not be read as failures.

---

## 7. Open items

1. **Routing.** Cause undetermined between macro-blocked layer fraction (20% -> 38%) and
   effective standard-cell utilization (~0.42 -> ~0.80). Separating them requires a run
   that varies one while holding the other — e.g. 9 macros on a die sized to hold effective
   utilization at 0.42, which isolates blocked fraction.
2. **`canonical_v2` is the only defensible signoff in the project** — and it is a 3-macro
   configuration with superseded abstracts.
3. **Setup timing.** Two runs report `setup_ws = -1679.08 ns` at a 30 ns period — roughly
   56x the cycle. No physical mechanism produces that; it indicates an SDC defect
   (unpropagated or undefined generated clock, or an IO path timed against the wrong
   reference). Not investigated.
4. **Frequency characterization does not exist.** 27 of 28 runs are at 30 ns. One run at
   32 ns. There is no sweep.
5. **`design__max_slew_violation__count = 998`** in a run labeled PASS, behind a gate that
   is off at every corner. Unaddressed.

---

## Summary

The perimeter macro arrangement solved global-routing congestion completely (overflow
301158 -> 0, wirelength 12.23M -> 6.10M um). Detailed routing then failed to converge at
~269,000 violations, 89% of them shorts distributed uniformly across all 35,111 nets.
Seven candidate mechanisms were tested against on-disk artifacts and eliminated. The
remaining difference — 3 macros at 20% blocked area versus 9 at 38%, with effective
standard-cell utilization roughly doubling — is measured but not attributed.

Separately, a checker audit across all 28 runs found that three of four PASS verdicts
were produced by corner-scoped gating: violations existed at corners the checker
configuration excluded from counting. One run, `canonical_v2`, survives that audit.

The audit tool itself produced four false verdicts during development, each caught by
comparing its output against the OpenLane source and the on-disk step artifacts. All four
shared a structure: a plausible default reported as a measurement.
