# Rebuild of s2b from a clean clone

Clone of stage2-axireg at 2ee2f85 (head.txt) into an empty folder, built with the two stages in docs/REPRODUCE.md: run_flow.sh with config_final_t1550.json, then scripts/eco/p119_t1550/replay_s2b.sh (run.sh). Wall time 5 h 48 min, peak memory 4.5 GB, exit 0 (time.txt, run_rb36.out.gz).

hashes.txt gives file, record hash and rebuild hash (first 16 hex). Steps 06 and 43 are compared with p119_final_t1550, the final files with p119_final_t1550_s2b. The synthesis netlist, the step 43 ODB and the final ODB, netlist and DEF are identical. The GDS file hash differs, as REPRODUCE.md says (dates and the SRAM sub-cell prefix).

XOR of the record GDS against the rebuild GDS, all layers, no ignore list: 0 differences (xor.xml, run_rb36_xor.out, xor_time.txt).

Control: move_one.py moves the first met1 (68/20) shape of the top cell by 1 um in x, in a copy of the rebuild GDS. The same XOR then gives 2 differences, both on 68/20 (control_xor.xml, run_rb36_ctl.out). The script prints the method name instead of the box; the two marker positions are in control_xor.xml.
