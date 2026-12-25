# Inputs of the gate-level runs, s2b

The simulated netlist (e76b4211ceb53944) is the final netlist of record (23871c2910780f15) with 22 names changed one to one: both have 1,444,407 tokens, and the 22 that differ are the 11 SRAM instances and 11 other instances named after them (netlist_diff.txt). The names lose their brackets, dots and backslash because the simulator needs plain names.

inputs.sha256 has the hash of each netlist, cell library, SRAM model and SDF file. recheck.txt hashes the inputs of image 0 of gls_sdf_500_max_ss_s2b_2026-12 again: all unchanged.
