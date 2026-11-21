# Repeat of the 14.5 ns STA runs of period_sweep_s2b_2026-11-19

sweep_down.sh rebuilt the 14.5 ns SDC from syn/constraints_t1550.sdc (only the two create_clock periods changed, checked by diff) and the 9 corner scripts from path_groups_s2b_2026-11-18, the same inputs as period_sweep_s2b_2026-11-19/down, and ran OpenROAD on each. run.out has the run time in seconds of 8 corners. The line for nom_tt_025C_1v80 is missing: the run was stopped about when that corner finished, and its log has all 4 PG lines.

pg_new.txt and pg_record.txt hold the PG summary lines of the new logs and of the committed down/ logs, 4 lines per corner. They are identical at all 9 corners (diff.txt is empty). The run was stopped after the 14.5 ns corners; 14.0 and 13.5 ns were not repeated.
