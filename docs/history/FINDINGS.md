# MNIST CNN Accelerator — Physical Design Findings

> History file: numbers belong to the run or date they name and are not current. Current signoff: p63_19ns_eco at 19 ns (docs/evidence/signoff_audit_2026-10-13).
>
> Outcome: the routing failure left open in section 7 was traced on 2026-09-26 to the weight ROM synthesized into logic. With the weights moved to two SRAM banks, detailed routing converged (DEBUG_JOURNAL.md D-030, DECISIONS.md DEC-02).

**Design:** `mnist_cnn_top` | **PDK:** sky130A (volare `0fe599b2`) | **Flow:** OpenLane 2.3.10, Classic
**Scope:** 28 run directories, forensic analysis only — no runs launched for this investigation.
**Date:** 2026-08-30 | **Revised:** 2026-09-06 (§3.2–§3.4, §7 item 1, Summary)
**Applies to:** the design and runs up to 2026-08-29, before the RTL changes of 2026-09-23; current results are in docs/RESULTS.md.

---

## What this document does not establish

Stated first, because it bounds everything below.

- **There is no routed design.** No run containing 9 OpenRAM SRAM macros has completed detailed
  routing. There is no GDS, no signoff, no LVS-clean layout for the current floorplan.
- **The routing failure cause is undetermined.** Seven candidate mechanisms were tested against
  on-disk evidence and eliminated. The remaining difference between routing and non-routing
  configurations is **macro count (3 vs 9) confounded with macro-blocked layer fraction
  (16–30% vs 40%)**. No run in the set varies one while holding the other.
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

Preserved at `docs/evidence/grt_zero_overflow_perimeter.txt`, with the macro placement that
produced it at `docs/evidence/macro_placement_perimeter_PASSING.cfg`
(md5 `0d2e85342ca61a3b5a4dcea482ee57b9`, byte-identical to the live
`pnr/openlane/macro_placement_v2.cfg`). That is the only intact placement chain of custody
in the project. The filename says PASSING; what passed was global routing.

Detailed routing then failed to converge. Violation trajectory:

    iteration 3:  276,724 violations   (2h40m)
    iteration 4:  269,039 violations   (2h32m)   delta -7,685
    iteration 5:  267,885 @ 30%        (killed)  delta -1,154 partial

At -7,685 per iteration and decaying, reaching zero from 269,039 requires ~35 further
iterations, ~90 hours, with the improvement rate already halving. The process was
terminated at 11:03 after 9.5 hours. Peak memory 3.7 GB; `dmesg` shows no OOM kill.
Termination was manual, and correct — the run was not converging.

Note on wirelength: DRT routed 5,630,699 um against GRT's 6,102,953 um estimate — 8% under,
not over. A figure of "+59.9% blowout" circulated during a later analysis pass; it compared
GRT-0018 against `route__wirelength__estimated` (3,522,390), which is an OpenSTA
parasitic-estimation input emitted at step 44, not a routing result.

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
| 6 | Tap cell density (67,034 taps, `FP_TAPCELL_DIST: 7` vs sky130 default 13) | Same cross-tab | **Refuted as cause.** All 9 converged runs used `FP_TAPCELL_DIST: 7`. Count is fully explained by arithmetic (OpenROAD's `-distance` is a half-pitch, so 7 gives a 14 um period; 67,034 / 785 rows = 85.4 per row = 25.1 um effective spacing after row cutting) but is not the routing failure. |
| 7 | GRT emitted guides through macro-blocked regions | `43-openroad-resizertimingpostgrt/after_grt.guide` vs macro bboxes | **Refuted.** 16 of 225,768 met1 guides and 34 of 97,569 met2 guides fall inside a macro footprint — 0.0%. GRT respected the obstructions. |

Two additional observations raised during the investigation and withdrawn:

- `[INFO DRT-0349] Number of macros: 442` — this is DRT's count of LEF cell *masters*
  (the sky130_fd_sc_hd library plus the SRAM), not instances. Benign.
- Instance count discrepancy (DRT reads 162,517 vs metric 159,571) — difference is 2,946
  physical-only cells binned separately by the metrics classifier. Not a different design.

A later analysis pass (2026-09-06) re-derived hypotheses 5 and 6 independently, plus a
claim that DRT violations appear in four localized spatial bursts. That claim was wrong:
the violation count in the DRT log updates only at 30/60/80/100%, and the 10% and 20%
readings are the previous iteration's carry-in. §1.2's uniformity reading was correct.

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

**Revised 2026-09-06.** An earlier version of this section applied 0.610 mm² of macro area
to all three-macro runs. That is wrong: `canonical_v2` predates `macro_views_v2/` and its
abstracts occupy **270,000 um²**, not 644,900. Per-run figures, read from each run's
`13-openroad-floorplan/or_metrics_out.json`:

| run | `design__instance__area__macros` | `design__core__area` | blocked |
|---|---|---|---|
| canonical_v2 | 270,000 | 1,707,440 | **15.8%** |
| canonical_v4_restore | 644,900 | 2,967,660 | **21.7%** |
| canonical_v5_iodelay | 644,900 | 2,967,660 | **21.7%** |
| baseline_v3b | 644,900 | 2,185,630 | **29.5%** |
| **RUN_2026-08-29** | **1,829,459** | **4,568,175** | **40.0%** |

Each SRAM blocks met1 and met2 across its full footprint: `OBS RECT 0.62 0.62 454.68 445.84`
against `SIZE 455.3 BY 446.46` — see hypothesis 1. Fraction is computed against **core**
area, not die, because macros are placed in core.

The abstracts used by the retired canonical line understate real SRAM area substantially:
`canonical_v2` at 270,000 um² for ~23 KB is 11,739 um²/KB; `baseline_v3b`/`canonical_v4` at
644,900 um² is 28,030 um²/KB; the real `sky130_sram_1kbyte_1rw1r_8x1024_8` is
203,273 um²/KB. Factors of 17.3x and 7.25x respectively.

### 3.3 Effective standard-cell utilization

**Revised 2026-09-06. Measured, not derived.**

An earlier version of this section derived effective utilization as
`reported_utilization x core_area / (die_area - macro_area)`, giving 0.42 for
`canonical_v5_iodelay` and 0.80 for `RUN_2026-08-29`, and flagged that the OpenLane metric
definition had not been verified in source.

**Both the derivation and the flag are now resolved. OpenLane already publishes the
corrected figure as `design__instance__utilization__stdcell`, and the derivation was wrong.**

The metric definition, verified by division against three runs spanning both `FP_SIZING`
modes:

    design__instance__utilization          = instance_area / core_area
    design__instance__utilization__stdcell = stdcell_area  / (core_area - macro_area)

    canonical_v2         relative   243,367 / (1,707,440 -   270,000) = 0.169306  reported 0.169306
    baseline_v3b         absolute   222,777 / (2,185,630 -   644,900) = 0.144592  reported 0.144592
    canonical_v4_restore relative   246,480 / (2,967,660 -   644,900) = 0.106115  reported 0.106115

Exact to six decimals in all three. **The formula is identical under `relative` and
`absolute` sizing**, so cross-group comparison is valid.

The earlier derivation's error was its numerator: `reported_utilization x core_area` is
*total* instance area, macros included. Dividing that by non-macro area double-counts the
macros. `design__instance__area__stdcell` excludes both macros and fill cells — verified at
`RUN_2026-08-29` step 38, where the log's stdcell total 441,823.75 minus the JSON's 430,766
equals 11,058.11, exactly the fill-cell area.

Final-stage values from `forensics/ledger.csv`:

| run | macros | blocked | `utilization_stdcell` | DRT |
|---|---|---|---|---|
| canonical_v2 | 3 | 15.8% | **0.2405** | 7 -> 0 |
| canonical_v4_restore | 3 | 21.7% | 0.1606 | 8 -> 0 |
| canonical_v5_iodelay | 3 | 21.7% | 0.1611 | 9 -> 0 |
| canonical_v6_rszcorners | 3 | 21.7% | 0.1611 | 9 -> 0 |
| baseline_v3b | 3 | 29.5% | 0.1995 | 6 -> 0 |
| sram_v8 | 9 | 40.0% | 0.2046 | did not converge |
| **RUN_2026-08-29** | **9** | **40.0%** | **0.2109** | **did not converge** |

The change from `canonical_v5_iodelay` to `RUN_2026-08-29` is **0.1611 -> 0.2109, a factor
of 1.31** — not the "roughly a doubling" previously stated.

*Stage caveat.* `RUN_2026-08-29` died at step 45, so its ledger figure is from step 44; the
converged runs report through step 75. Between those steps only `fillinsertion` adds cells,
and fill is excluded from `design__instance__area__stdcell` (verified above), so the
figures should be comparable. This is inferred, not measured — no converged run's step-44
metric was extracted for a like-for-like check.

### 3.4 What this supports and what it does not

**Revised 2026-09-06. The previous version of this section is falsified by the ledger.**

It read: *"Macro-blocked fraction and effective utilization move together across every
available run. No run in the set varies one while holding the other."*

`canonical_v2` does. At **15.8% blocked and 0.2405 stdcell utilization** it has the
*highest* effective utilization of any run in the set — higher than the failing run's
0.2109 — and the *lowest* blocked fraction. It converged in 7 iterations.

Between `canonical_v2` and `RUN_2026-08-29` the two terms move in opposite directions:

    blocked fraction:      15.8%  ->  40.0%    (up)
    stdcell utilization:   0.2405 -> 0.2109    (down)

**Effective standard-cell utilization is not the discriminator.** The converged set spans
0.1606 to 0.2405 and the failing set sits at 0.2046-0.2109, inside that range.

**Supported:** the design converges at 3 macros and 15.8-29.5% blocked area, across
stdcell utilizations from 0.16 to 0.24. It does not converge at 9 macros and 40.0% blocked,
at 0.20-0.21.

**Not established, and the real confound:** **macro count (3 vs 9) is inseparable from
blocked fraction (<=29.5% vs 40.0%)**. Every three-macro run is below 30% blocked; both
nine-macro runs are at 40.0%. No run exists at 9 macros and low blocked fraction, or at 3
macros and 40% blocked.

Nine macros is also a topology change, not only an area change: 92 nets cross the die from
perimeter macros to central logic (64 `dout1_bus` plus 28 broadcast address/data), all 52
macro pins are on met3/met4 with `OBS` on met1-met4, and `#macroValidViaAp = 0` — every
macro pin must be approached laterally. None of that scales with blocked fraction.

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

Consequence for §3: `baseline_v3b` appears in the converged set and its DRT convergence
(12,894 -> 0 in 6 iterations) is real, but its timing PASS is void on both Hold and Setup.
Its DRC/DRT result may be cited; its timing result may not.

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

**§3.3 and §3.4 were revised on 2026-09-06 under that rule.** The derived effective
utilization was the most plausible reading of an unverified metric definition, stated as a
finding. The ledger this tooling produced contained the measured value the whole time.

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
| `FP_TAPCELL_DIST` | 7 um | `-distance` is a half-pitch, so a 14 um period; 67,034 taps |
| `RUN_HEURISTIC_DIODE_INSERTION` | `True` | 57,298 diodes present at step 43 |
| `RUN_ANTENNA_REPAIR` | `False` | diodes inserted without antenna-ratio checking |
| `DIODE_ON_PORTS` | `'in'` | 25 diodes at step 41 |
| `PDN_OBSTRUCTIONS` | `None` | not causal (hypothesis 4) |
| `FP_CORE_UTIL` | 30 / 40 / 50 | **inert where `FP_SIZING: absolute`** — floorplan log states "Using the set CORE_AREA; ignoring core margin parameters" |

Note on `FP_TAPCELL_DIST` and diode insertion: both are unconventional and inflate
instance count (124,332 of 159,571 instances are taps and diodes; logic is 30,581 cells,
19%). Neither causes the routing failure — all nine converged runs used identical
settings — but both are worth revisiting for area.

The heuristic diode pass inserts on **net span**, not antenna ratio:
`openlane/scripts/odbpy/diodes.py:282` reads
`if (span < self.threshold_microns) and not io_protect`, with
`HEURISTIC_ANTENNA_THRESHOLD: 90` meaning 90 um and the test being *less than*. Short nets
get diodes. The pass never reads `antenna.rpt`. That is the mechanism behind
`RUN_ANTENNA_REPAIR: False` producing 57,298 diodes against 1,780 antenna-violating nets.
`1-odb-fuzzydiodeplacement` reports 30,213 inserted while the next step's census reads
57,298 — a gap of 27,060, unexplained.

### 6.1 Run inventory caveat

The 28 runs span at least two distinct configurations, separated by the commit that added
`HOLD_VIOLATION_CORNERS` and `RSZ_CORNERS`: 14 runs pre-change, 13 post-change, 1 unique
(`canonical_v6_rszcorners`). Cross-group metric comparisons are not controlled.

Six runs are duplicate pairs with bit-identical setup and hold slack:
(`RUN_2026-08-06_13-49-45`, `golden_v1`), (`RUN_2026-08-27_13-18-13`, `RUN_2026-08-28_13-01-44`),
(`antenna_fix_attempt`, `canonical_v2`), (`canonical_v3_postfix`, `canonical_v3_zerofix`),
(`sram_v6`, `sram_v8`). Twelve directories, six distinct results.

Two commit messages describe the same macro views in contradictory terms:

    a2b9443  baseline_v3b: first signoff with honest macro views
    9e03001  D-020: replace empty macro abstracts with real OpenRAM SRAM

The GDS settles it. `pnr/openlane/macro_gds_v2/feature_buffer.gds` (removed in the cleanup; kept in tag
`archive-2026-09`) is 3,454
bytes: **1 cell, 52 polygons, 0 references, 0 labels, layer 68/20 (met1)
only**, bounding box 0,0 - 5800,5800 um. The PDK
`sky130_sram_1kbyte_1rw1r_8x1024_8.gds` is 9,277,682 bytes: 157 cells, 17,461
top-cell polygons, 5,847 references, 58 labels, layers 64/68/69/70/71,
bounding box 0,0 - 455.3,446.46 um.

The abstracts had a LEF and a GDS and therefore looked like macros. They had
no Liberty file, so they contributed no timing arcs, and no SPICE model, so
LVS had nothing to compare. `a2b9443`'s "honest" was relative to what
preceded it; it is not a claim that survives contact with the file.

`archive/killed_area0_run` and `archive/killed_delay3_run` both stop at `yosys-synthesis`.
Manual termination and a tool failure leave the identical filesystem signature; these two
cannot be distinguished from disk and should not be read as failures.

Config alone does not identify a run. `baseline_v3b` and `canonical_v3_postfix` have
byte-identical `resolved.json` and different results (-0.534630 / 877 vs +1.757169 / 883);
commit `bc8e8b9` changed the SDC between them. The SDC and RTL move independently of
`resolved.json`. See `docs/evidence/D-015_baseline_audit.md` §4.

---

## 7. Open items

1. **Routing.** Cause undetermined. **Revised 2026-09-06:** the confound is
   **macro count (3 vs 9) against macro-blocked layer fraction (<=29.5% vs 40.0%)**, not
   blocked fraction against effective utilization — see §3.4, which is falsified by
   `canonical_v2`. Separating the surviving pair requires a run at 9 macros and low blocked
   fraction, i.e. nine real SRAMs on a substantially larger die, or 3 macros forced to 40%
   blocked. Note that nine macros is also a net-topology change (92 nets crossing the die
   from perimeter macros to central logic), which no die-size probe controls for.
2. **`canonical_v2` is the only defensible signoff in the project** — and it is a 3-macro
   configuration with superseded abstracts understating real SRAM area by 17.3x.
3. **Setup timing.** Two runs report `setup_ws = -1679.08 ns` at a 30 ns period — roughly
   56x the cycle. No physical mechanism produces that; it indicates an SDC defect
   (unpropagated or undefined generated clock, or an IO path timed against the wrong
   reference). Not investigated.
4. **Frequency characterization does not exist.** 27 of 28 runs are at 30 ns. One run at
   32 ns. There is no sweep. The 30 ns period itself traces to `canonical_v2`'s +4.909 ns
   at `max_ss`, measured on macros with no Liberty file — see `docs/HARNESS.md` and
   `docs/evidence/D-015_baseline_audit.md`.
5. **`design__max_slew_violation__count = 998`** in a run labeled PASS, behind a gate that
   is off at every corner. Unaddressed.
6. **`RSZ_DONT_TOUCH_LIST` is `null`** in `pnr/openlane/config.json` and in every run,
   while `syn/constraints.sdc` records the fix as RESOLVED on 2026-08-26. Ten
   hand-instantiated buffers are unprotected; `canonical_v6_rszcorners` shows 10 of 12
   were resized, including `u_rstbuf_conv` buf_16 -> buf_8.
7. **No logical equivalence check has ever run.** `RUN_EQY: False` in every run on disk.
   Synthesis performs two `retime {D}` passes; nothing connects the netlist to the RTL.

---

## Summary

The perimeter macro arrangement solved global-routing congestion completely (overflow
301158 -> 0, wirelength 12.23M -> 6.10M um). Detailed routing then failed to converge at
~269,000 violations, 89% of them shorts distributed uniformly across all 35,111 nets.
Seven candidate mechanisms were tested against on-disk artifacts and eliminated.

The remaining difference is **3 macros at 15.8-29.5% blocked core area versus 9 macros at
40.0%**. Effective standard-cell utilization, measured from
`design__instance__utilization__stdcell` rather than derived, is **not** the discriminator:
the converged set spans 0.1606 to 0.2405 and the failing set sits at 0.2046-0.2109, inside
that range. `canonical_v2` converged at the highest effective utilization in the set,
0.2405, and the lowest blocked fraction, 15.8%. Macro count and blocked fraction remain
inseparable from what is on disk.

Separately, a checker audit across all 28 runs found that three of four PASS verdicts
were produced by corner-scoped gating: violations existed at corners the checker
configuration excluded from counting. One run, `canonical_v2`, survives that audit.

The audit tool itself produced four false verdicts during development, each caught by
comparing its output against the OpenLane source and the on-disk step artifacts. All four
shared a structure: a plausible default reported as a measurement. §3.3 and §3.4 of this
document had the same structure and were revised on 2026-09-06 against the ledger that
tooling produced.
