# Verilator lint of the RTL of record (flow step of the s2b run)

Copied from step 01-verilator-lint of the run behind the s2b layout (p119_final_t1550): the step's log, its command (COMMANDS), the lint metrics from its state_out.json, and the 12 RTL files it read (rtl_files.txt, from the run's resolved.json VERILOG_FILES).

Result: design__lint_warning__count 0, design__lint_error__count 0, design__lint_timing_construct__count 0; the log has no %Warning line. The run synthesized the RTL of record (equivalence_s2b_2026-10-29 compares that RTL with the run's synthesis netlist). lint_fix_2026-10-15 records how the count went from 443 to 0 without moving any source line.
