# Enable flops in the synthesized design

enable_flops.py reads the flop counts from Yosys's statistics before technology mapping (reports/pre_techmap.json of step 06-yosys-synthesis of p119_final_t1550, hash in inputs.txt). Flop types with an enable input ($_DFFE_, $_SDFFE_, $_SDFFCE_) are counted as enable flops.

Result (result.txt): 2,607 of 2,758 flops have an enable (94.5 %); 151 do not. The final netlist has 2,753 flops; 5 were removed after this point. The mapped netlist has no enable-flop cells (no edfxtp): every enable is built as a feedback path into a plain dfxtp, so each of these flops is clocked every cycle. These 2,607 flops are the clock-gating candidates.
