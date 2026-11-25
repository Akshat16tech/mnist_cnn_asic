# Draft report: OpenLane 2 checkers pass a run when its violations sit at corners the wildcard does not match

Status: draft, not filed, not yet checked against existing OpenLane 2 issues. Seen with OpenLane 2.3.10.

## Summary

The timing and design-rule checkers in `openlane/steps/checker.py` compare violation counts per corner and only fail on corners that match the checker's corner wildcard. Violations at unmatched corners become warnings. Two settings make this easy to hit without noticing:

- `HOLD_VIOLATION_CORNERS` unset falls back to `TIMING_VIOLATION_CORNERS`. A project that sets `TIMING_VIOLATION_CORNERS` to `['*tt*']` passes a run whose 24 hold violations are all at `max_ss_100C_1v60`.
- The shipped default for `MAX_SLEW_VIOLATION_CORNERS` and `MAX_CAP_VIOLATION_CORNERS` is `['']`. It is a non-empty list, so the fallback does not apply, and the empty wildcard matches no corner. In one run 998 max-transition violations sat behind that gate.

## Evidence (checker.py, OpenLane 2.3.10)

- Lines 474 to 479 build the per-checker variable name from `TIMING_VIOLATION_CORNERS`.
- Lines 486 to 487 read the per-checker value and fall back only when it is falsy.
- Line 537 compares `metrics[f"{basename}:{corner}"] > threshold` per matched corner; the aggregate metric is never tested.
- Lines 545 to 546 raise for matched corners and only warn for the rest.
- Line 447 documents `['']` as matching no corners.

Across 28 runs of one design, 23 carried the `['']` default for slew and cap. Runs with 24 and 21 hold violations passed while runs with 3 failed, because the 3 sat at a matched corner.

## Reproduction

Run any design whose hold violations are at an SS corner with `TIMING_VIOLATION_CORNERS: ['*tt*']` and `HOLD_VIOLATION_CORNERS` unset: the hold checker passes and logs warnings. Leave `MAX_SLEW_VIOLATION_CORNERS` at its default on a design with slew violations: the checker passes at every corner.

## Suggested fix

Default the slew and cap corner lists to `['*']` (or fall back when the list matches no corner), and print, at the checker step, the corners it evaluated and the violations it skipped.
