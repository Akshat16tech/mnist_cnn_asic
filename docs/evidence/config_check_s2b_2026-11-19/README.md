# Config and library check of the s2b layout

facts.txt is the output of config_facts.py, run twice with identical output. It reads pnr/openlane/config_final_t1550.json and the resolved.json, warning.log and step 11 checks.rpt files of runs p119_final_t1550 and p119_final_t1550_s2b. No config was changed.

## Keys

The config file has 96 keys. 90 reach resolved.json in both runs (331 resolved keys each). The other 6 are notes named _COMMENT_*, which the flow does not read. The flow logs carry no warning about an unknown, deprecated or unused key.

## Checks switched off in the flow

RUN_MAGIC_DRC and RUN_EQY are False in both runs, so neither Magic DRC nor the flow's equivalence step ran inside these runs. Equivalence of the final netlist was checked outside the flow (equivalence_s2b_2026-10-29). ERROR_ON_LINTER_WARNINGS and ERROR_ON_LONG_WIRE are False. Every other ERROR_ON_ switch listed in facts.txt is True. DRT_THREADS, STA_THREADS and KLAYOUT_DRC_THREADS are left to the tool; KLAYOUT_XOR_THREADS is 1.

## Liberty

LIB maps each of the three corner families to one sky130_fd_sc_hd file (tt_025C_1v80, ss_100C_1v60, ff_n40C_1v95). The SRAM macro maps every corner to sky130_sram_1kbyte_1rw1r_8x1024_8_TT_1p8V_25C.lib. The flow's own multi-corner STA therefore times the SRAMs at typical. The 9-corner tables in path_groups_s2b_2026-11-18 and corner_checks_s2b_2026-11-18 load the estimated SS and FF SRAM libraries instead.

## Warnings

warning.log has 96 lines in p119_final_t1550 and 17 in s2b. All of them are listed with counts in facts.txt. They are the virtual clock vclk_host note, SRAM Liberty parse notes, the max slew list below, one long wire line (WIRE_LENGTH_THRESHOLD 1000 um, waiver W-LONGWIRE), VSRC_LOC_FILES not set for the IR step, the skipped Magic DRC metric, 32 top level outputs without antenna diffusion data, and in the base run LEF58_ENCLOSURE notes from detailed routing, 3 nets without a global route note and 2 resizer wire length notes.

## Max slew in the flow STA

| corner | violations | on SRAM addr0/addr1 | other | worst slack ns |
|---|---|---|---|---|
| max_ss_100C_1v60 | 220 | 220 | 0 | -0.028946 |
| nom_ss_100C_1v60 | 220 | 220 | 0 | -0.027252 |
| min_ss_100C_1v60 | 220 | 220 | 0 | -0.02569 |
| max_tt_025C_1v80 | 60 | 60 | 0 | -0.005128 |
| nom_tt_025C_1v80 | 45 | 45 | 0 | -0.003207 |
| min_tt_025C_1v80 | 27 | 27 | 0 | -0.001654 |
| ff corners | 0 | 0 | 0 | |

Every violation is an SRAM address pin against the 0.04 ns max_transition of the SRAM Liberty (waiver LIM-15 / W-SLEW). No standard cell pin violates. Max cap and max fanout counts are 0 at all 9 corners in final/metrics.json.
