# Lint of the s2b RTL with and without its source pragmas

Input: rtl tree 068e4c166492f3311414558b861824a11958c005, the same tree as at f9f7149, linted with scripts/checks/lint/run_lint.sh on two git archive copies in a scratch folder. The repo RTL was not changed.

As written: 0 warnings (as_is.log).

With every /* verilator lint_off */ and lint_on pragma removed: 25 warnings, 9 PINCONNECTEMPTY, 11 UNUSEDSIGNAL, 4 WIDTHEXPAND, 1 WIDTHTRUNC (stripped.log). RTL line count is the same before and after the strip (summary.txt).

Pragmas in the source: 24 lint_off lines, per file in pragma_counts.txt.
