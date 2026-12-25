# Settings and ABC record of the synthesis run, s2b

Copied from step 06-yosys-synthesis of p119_final_t1550. Its netlist a0bf2e0802fbd65d is the synthesis netlist of record. Nothing was run again.

- resolved_synth_keys.txt: the 42 synthesis, clock and constraint settings in resolved.json.
- COMMANDS, DELAY_3.abc and synthesis.abc.sdc: what Yosys and ABC were given. DELAY_3.abc has the placeholder {D} on 2 lines, so ABC had no clock-period target (docs/VERIFICATION.md).
- pre_techmap.rpt, post_dff.rpt and stat.rpt: the Yosys reports.
- abc_log_lines_5949_5998.txt: the mapping run in yosys-synthesis.log (sha256 61823e19ec8d9861).
- abc_messages.txt: the 3 messages of ABC in that run. One is marked Error, "The network is combinational". ABC went on after it and wrote the mapped netlist (log line 5997).
