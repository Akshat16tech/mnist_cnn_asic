# Addendum 2026-09-29

hand_calcs.txt (commit 1ba2135) is empty: hand_calcs.py stopped on a Python 3.10 syntax error (a backslash inside an f-string expression) before printing, and the commit was not gated on the script's exit code. hand_calcs_v2.py is the same script with that one line rewritten; hand_calcs_v2.txt is its output and is the evidence for this folder. The ledger row for hand_calcs.txt is superseded by the row for hand_calcs_v2.txt.
