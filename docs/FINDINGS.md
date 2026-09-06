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
--------------------------------------------------------------------------
7. WITHDRAWN CLAIMS AND FAILED CITATIONS
--------------------------------------------------------------------------

Two distinct failure families appear in this project. The first is more
serious and leads this section, because each instance is a pointer a
reader can follow to a file that does not support the claim.

Every item names the measurement that killed it.

==========================================================================
7A. CITATIONS WHOSE TARGETS DO NOT SUPPORT THE CLAIM
==========================================================================

Four instances, all in this project's own record.

7A.1  docs/evidence/regression_497of500_2026-08-27.xml

  THE FILE IS NAMED FOR A RESULT IT DOES NOT CONTAIN.

  1,400 bytes, saved 2026-08-27 12:19, thirteen minutes after
  tb/test_top/results.xml (12:06). Byte-identical content: same
  random_seed 1787809819, same sim_time_ns 252,953,400, four testcases,
  four failures, zero passes. Test 1 KeyboardInterrupt at 2,760 s;
  tests 2-4 SimFailure, "Simulator shut down prematurely." [V]

  252,953,400 ns at 10 ns/cycle and ~3.35e6 ns per image is 25.7 of the
  500 images. The run was manually terminated at 46 minutes into a
  5-hour test. [I]

  DEBUG_JOURNAL.md line 1716 cites this file for "497/500 ... identical
  to the golden model image for image." [V] The claim is true and is
  established by D-016 against the 2026-08-12 log. The citation points at
  the wrong file.

  KILLED BY: reading the file. tail -25 shows four <failure> elements.

7A.2  D-G1

  A CITATION TO A LABEL THAT EXISTS NOWHERE.

  DEBUG_JOURNAL.md line 1721 reads "a fifth figure alongside D-G1's
  328,650 / 354,951 / 361,280 / 444,023." [V]

  grep -rIn "D-G1" across the repo returns exactly one hit: line 1721,
  the citation itself. [V] There is no D-G1 entry in DEBUG_JOURNAL.md or
  in any other file.

  The four figures are not fabricated. They are drawn from at least three
  sources: 328,650 from sim/top_results.json, 354,951 from the retracted
  PROVENANCE.md, 444,023 from sim_top/test_top.py:10 -- a retired
  harness at a different clock period. [V] The attribution is wrong; the
  numbers exist. See docs/HARNESS.md section 3.6.

  KILLED BY: grep. One hit, and it is the citation.

7A.3  docs/PROVENANCE.md -> tb/test_top/results.xml for 497/500

  A REAL NUMBER, POINTED AT A FILE THAT IS OVERWRITTEN EVERY RUN.

  PROVENANCE.md states "497/500 real MNIST images correct, extended
  regression, see tb/test_top/results.xml." [V]

  497/500 is real and fully sourced:
    docs/evidence/regression_500_postfix_2026-08-12.log line 1020,
    RESULT: 497/500 correct, mismatches [(340,5,3),(449,3,5),(460,5,9)],
    500 verdict lines. [V]
    DEBUG_JOURNAL D-003, D-005, D-008-continued all carry it. [V]
    DESIGN_SUMMARY.md line 602 cites DEBUG_JOURNAL D-003 -- correctly. [V]

  results.xml is regenerated by every `make` in tb/test_top/. It held the
  497/500 XML on 2026-08-12 and does not now.

  KILLED BY: reading both files. The number is in the .log, not the .xml.

  NOTE: an earlier draft of this section claimed the number itself was
  fabricated and that DESIGN_SUMMARY.md and DEBUG_JOURNAL.md were
  contaminated with it. Both claims are WITHDRAWN. Only the
  self-retracted PROVENANCE.md has the stale pointer.

7A.4  docs/PROVENANCE.md -> RUN_2026-07-28_16-58-26

  THE RUN EXISTS. THE PATH IS STALE. THE FIGURES ARE PARTLY WRONG.

  PROVENANCE cites the run at pnr/openlane/runs/. It is at
  archive/superseded_runs/RUN_2026-07-28_16-58-26/, with a complete
  final/ directory: def, gds, lef, lib, mag, nl, pnl, sdc, sdf, spef,
  spice, odb, metrics.json, metrics.csv. [V]

  D-015 section 5.1 states "ls on that directory returns No such file or
  directory. Every figure sourced to it is therefore unverifiable." [V]
  That audit checked pnr/openlane/runs/ and not archive/. The figures are
  verifiable, and checking them gives a different result:

    PROVENANCE claim          metrics.json         verdict
    ---------------------------------------------------------------
    die 1,754,360 um^2        1,844,350            WRONG, -89,990
      (1319.175 x 1329.895)
    core ~1,798,972 um^2      1,798,710            off by 262 (0.015%)
    util 36.06% / 24.05%      35.7323% / 24.3813%  WRONG
    PL_TARGET_DENSITY_PCT 55  no run uses 55       WRONG (D-015 5.2)
    2 pin / 2 net antenna     2 / 2                CORRECT
    DRC magic + klayout       0 / 0                CORRECT
    LVS                       all 7 counters 0     CORRECT
    9-corner post-route       9 corners present    CORRECT
    clock 30 ns               CLOCK_PERIOD 30      CORRECT
    354,951 cycles            no surviving run     UNVERIFIED
                                                               [all V]

  The document is mostly right, which is what makes the wrong figures
  hard to spot. The signoff itself is genuine: DRT converged
  32,435 -> 17,747 -> 16,669 -> 3,145 -> 152 -> 13 -> 7 -> 1 -> 0 over
  nine iterations, setup WS +2.749 ns at max_ss across all nine corners,
  hold WS +0.076 ns at max_ff, DRC 0/0, LVS 0. [V]

  This is the only fully-closed 9-corner signoff in the project. It is on
  the retired canonical line, whose macros were the 52-rectangle
  abstracts.

  KILLED BY: reading archive/.../final/metrics.json, which was on disk
  throughout and which neither D-015 nor this session's earlier passes
  opened.

7A.5  BORDERLINE -- docs/evidence/macro_placement_perimeter_PASSING.cfg

  The file is correct and preserved: md5 0d2e85342ca61a3b5a4dcea482ee57b9,
  identical to pnr/openlane/macro_placement_v2.cfg. [V] It is the only
  intact chain of custody for a macro placement in this project.

  Its companion, grt_zero_overflow_perimeter.txt, is 897 bytes containing
  GRT-0096 and GRT-0018 only -- the congestion table and wirelength from
  RUN_2026-08-29 step 38. [V] Every figure matches that run's log.

  The filename asserts PASSING. What passed was global routing. The
  design has never completed detailed routing. [V] "PASSING" is ambiguous
  between "passed GRT" and "passes"; the evidence supports only the
  first.

  Listed as borderline, not as a failure: the artifact is genuine and the
  claim it supports (GRT overflow 0, wirelength 6,102,953 um) is exactly
  what it contains.

==========================================================================
7B. MEASUREMENTS MISREAD -- A FIELD READ AS MEASURING X WHEN IT MEASURED Y
==========================================================================

All of the following were asserted during the 2026-09-06 analysis pass and
later killed. Several survived multiple turns and were used to rank other
candidates before they fell.

7B.1  FOUR-BURST SPATIAL SIGNATURE -- carried four turns, drove the ranking

  Claimed: violations appear in four discrete bursts of 52-57k separated
  by clean spans, matching the four inter-macro channels; congestion is
  localized.

  KILLED BY: the violation count updates only at 30%, 60%, 80% and 100%
  in every iteration of both runs. The 10% and 20% readings are the
  carry-in from the previous iteration -- iteration 1 of RUN_2026-08-29
  reads "10% with 311996", which is iteration 0's final total. Iteration
  0's carry-in is zero, which is why it read "0 violations" and looked
  like a clean region.

  Four increments across four checkpoints covering ~25% of the schedule
  each means violations are approximately UNIFORM at that sampling scale
  -- the opposite of the inference drawn.

  The check was one line: read the 10% value in any iteration after the
  first.

7B.2  GUIDE DENSITY EXCEEDS TRACK CAPACITY -- killed one turn after being
      presented as confirmation

  Claimed: 8,403 met1 and 8,273 met2 gcells demand more guides than the
  layer has tracks; met1 p75 = 21 against 20 physical tracks; the guides
  were infeasible when GRT handed them over.

  KILLED BY TWO INDEPENDENT ERRORS:

  (a) The guide file is `netname \n ( \n rects \n )`. The parser filtered
      on rectangle lines and discarded net names and parens. It counted
      RECTANGLES, not NETS. Net _00000_ alone contributes two met1
      rectangles.

  (b) A guide is a routing CORRIDOR permitting a wire somewhere inside
      it. It does not reserve a track. Comparing guide-rectangle count to
      physical track count is a category error:
      rectangles-per-gcell-AREA against tracks-per-gcell-EDGE.

  The size histogram makes (a) concrete: 825 met1 guides span 10 gcells
  each, every one inflating ten separate bins by one.

  An earlier version of the same parse was wrong in the opposite
  direction, binning only each guide's lower-left corner and reporting
  23,370 of 101,124 gcells "occupied" -- which no design routing 5.4M um
  of wire could be.

  The contradiction this was meant to resolve -- GRT-0096 reporting
  0/0/0 while the parse claimed 8,403 over-capacity gcells -- dissolves.
  There was no contradiction. There was a bad measurement.

7B.3  GPL/GRT/DRT RECONCILIATION AS MEAN-VERSUS-TAIL

  Claimed: FastRoute's 28% is an area-weighted mean erasing a long right
  tail; GPL's percentile FinalRC saw the tail; DRT hit it. Concluded
  "GPL was right and I was wrong to dismiss it."

  KILLED BY: built entirely on 7B.2. Withdrawn with it.

  The position immediately preceding it -- "FastRoute is the accurate
  one, RUDY's 37,900 tiles are an artifact of net topology" -- was also
  asserted without measurement and also withdrawn. Both sides of that
  question were argued confidently and neither was ever measured.

7B.4  DIODES AS ROOT CAUSE -- asserted twice
  KILLED BY: sram_v10_nodiode. 224,601 violations with zero diodes,
  83.9% shorts, met1 104,198 / met2 69,033 -- same layers, same
  proportion.

7B.5  "class:antenna_cell = 57,298 COUNTS SOMETHING OTHER THAN DIODES"
  KILLED BY: the step-43 cell type report reads "Antenna cell 57298
  143382.52" literally. 143,382.52 / 57,298 = 2.5024 um^2 = 0.92 um =
  2 sites = sky130_fd_sc_hd__diode_2.

7B.6  "THE DIODE PASS IS ~5,100 CELLS"
  KILLED BY: both runs in the delta had already completed diode
  insertion. The comparison measured nothing relevant.

7B.7  "sram_v10 IS WORSE NORMALIZED -- 1.820 vs 1.658 SHORTS/COMPONENT"
  KILLED BY: cross-netlist comparison against a run with a different
  flow (RUN_POST_GRT_DESIGN_REPAIR true, +268 buffers). Invalid.

7B.8  "BOTH v9 AND v10 RESUME POST-DIODE; THE EXPERIMENT IS CONTAMINATED"
  KILLED BY: state_in.json. v10 resumes from sram_v8/38-globalrouting,
  before the diode steps at 40 and 41.

7B.9  "DIODE_ON_PORTS: none STRIPPED THE INHERITED DIODES"
  KILLED BY: the same file. Earlier resume point; nothing to strip.
  7B.8 and 7B.9 both fit 157,393 - 55,095 = 102,298 equally well, and
  the state file was the discriminator all along.

7B.10 "FP_TAPCELL_DIST 7 HALVES THE PDK DEFAULT OF 14"
  KILLED BY: 67,034 taps / 785 rows = 85.4/row; 4651 / 85.4 = 54.5
  sites = 25.1 um. OpenROAD's -distance is a half-pitch; 7 gives a
  14 um period, the PDK-typical value.

7B.11 HPWL RATIO 1.84 AS A QUALITY METRIC
  KILLED BY: numerator from the step-38 netlist (34,819 nets),
  denominator from step-33 (31,243 nets). Two netlists 11% apart. The
  accompanying "1.1-1.3x is well-behaved" was a guess with no source.

7B.12 "GRT-TO-DRT WIRELENGTH BLOWOUT OF +59.9%"
  KILLED BY: computed against route__wirelength__estimated = 3,522,390,
  an OpenSTA parasitic-estimation quantity from step 44, not GRT output.
  GRT-0018 at step 38 reads 6,102,953. DRT routed 5,630,699 -- 8% UNDER
  the GRT estimate, not 60% over.

7B.13 "ALL FIVE PDN-0110 MISSING VIAS ARE ABOVE A MACRO"
  KILLED BY: all five sit at y = 489.70; the bottom macro row ends at
  y = 479.10. They are 10.6 um above it, in the halo channel, on the
  stdcell grid. No macro power pin lost a via. Every macro receives
  exactly 44 met4 PDN segments (g7 receives 46).

7B.14 "CTS REMOVED ~2,946 CELLS"
  KILLED BY: or_metrics_out.json excludes clock_buffer and
  clock_inverter from design__instance__count while listing them
  separately. The log reads 104,848 = 104,278 + 373 + 197.

7B.15 DIODE AREA ARITHMETIC FLAGGED AS AN ANOMALY
  KILLED BY: diode_2 is 2 sites, 2.5024 um^2, not the 3 sites /
  3.7536 um^2 guessed. The anomaly was in the guess.

7B.16 PICTURE COMPLETE DECLARED PREMATURELY
  Declared on a run inventory and a routing diagnosis. At that point 6
  of 16 flow stages had never been opened and 4 of 12 RTL files had been
  read. Retracted; the pass was redone stage by stage.

7B.17 "335,160 IS THE CURRENT MEASURED CYCLE COUNT"
  Presented as a corrected record replacing 328,650 and 65,773.
  KILLED BY: DEBUG_JOURNAL D-023, 2026-08-27, had already logged
  335,160, 65,773, the 10 ns vs 30 ns clock discrepancy, and the
  explicit verdict "Neither number has a documented measurement
  boundary. Unresolved." Three of the five figures were re-derived, not
  discovered. A second run then produced 361,280 from the same binary,
  so the figure is not stable either. See docs/HARNESS.md section 3.

==========================================================================
7C. THE PATTERN
==========================================================================

Family 7B is one error repeated: a number was read as measuring X when it
measured Y.

  class:antenna_cell         read as "not diodes"      -- was diodes
  10%/20% violation reading  read as a measurement     -- was carry-in
  guide rectangles           read as track demand      -- was corridors
  route__wirelength__est.    read as GRT output        -- was STA input
  FP_TAPCELL_DIST            read as full pitch        -- is half-pitch
  or_metrics instance_count  read as total             -- excludes classes
  design__instance__util     read against core         -- excludes macros
  FP_CORE_UTIL               read as active            -- inert under
                                                          absolute sizing
  TotalRouteOverflow         read as the GPL objective -- objective is
                                                          FinalRC
  cross-run component delta  read as the diode count   -- both post-diode
  `cycle=` in the test log   read as inference cycles  -- polling count

Family 7A is a different error: a citation was written and never
followed.

The same class is present in the flow's own configuration:

  HOLD_VIOLATION_CORNERS      *tt* only, while hold is worst at ff and no
                              ff SRAM Liberty exists                 [V]
  RSZ_DONT_TOUCH_LIST         null in config.json and in every run, while
                              constraints.sdc records the fix as RESOLVED
                              on 2026-08-26                          [V]
  SDC v1 exceptions           three of four bound to zero objects and
                              warned at every OpenROAD invocation for an
                              entire run; nothing failed and nothing
                              noticed                                [V]
  macro abstracts             had a LEF and a GDS and therefore looked
                              like macros; 52 rectangles on one layer,
                              no Liberty, no SPICE                   [V]

RULE:

  Before reasoning from any field, state what that field measures and
  whether that was confirmed or assumed.

  Before citing a file, open it.

==========================================================================
7D. ATTRIBUTION
==========================================================================

This section is dated 2026-09-06. The discipline it describes is not new
to this project and did not arrive with this pass.

docs/DEBUG_JOURNAL.md, 110 KB, entries D-003 through D-024, has been
recording the same class of error since 2026-08-12: [V]

  D-016 (2026-08-14) traced a model/RTL divergence of 490 vs 497 to two
  defects in the PYTHON REFERENCE -- wrong FC reshapes (128,400) and
  (10,128) against real dimensions 400x32 and 32x10, and an unquantized
  golden file storing raw MNIST bytes where the RTL testbench applies
  quantize_pixel(). Correcting both: 484 -> 490 -> 497/500, miss set
  identical to RTL image for image. Neither defect was in hardware.

  D-008 (2026-08-12) states "500/500 fails the test. The number to read
  is the RESULT: line above it" -- documenting in advance the exact trap
  this pass fell into when it read results.xml's four failures as a
  design failure.

  Line 217 states "Every accuracy figure for this design was measured
  with this bug present -- 497/500, the 10/10, and the baseline_v3b GDS.
  Any fix invalidates that regression baseline until it is re-run." The
  invalidation was raised, the fix was made, the regression was re-run,
  and the number held with the same three mismatches. That is the pattern
  working correctly.

  D-015 (2026-08-14) audits PROVENANCE.md, enumerates four defects, and
  WITHDRAWS ITS OWN FOURTH on further evidence, with the reasoning that
  the two commit anchors record different events correctly and neither
  file should change.

  D-023 (2026-08-27) enumerates five conflicting throughput figures and
  records them as unresolved rather than picking one.

Four of this pass's withdrawn hypotheses would have been caught by
reading DEBUG_JOURNAL.md before starting. It was one `ls docs/` away for
the entire session and was not opened until a grep forced it.
