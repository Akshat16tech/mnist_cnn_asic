# Layer scoreboard and coverage bins, 500 images (s2b RTL)

`tb/test_scoreboard` on images 0 to 499 (SB_IMAGES), Verilator 5.048. For every image it checks
every feature-buffer write against `model/full_golden_model.py` by RTL address (conv1 5,408
values, pool1 1,352, conv2 1,936, pool2 400), the FC1 accumulators and 32 outputs, the FC2
logits, the digit and `w_loaded` = 14,344.

Result (`sb500.log`, `sb500.json`): PASS=1 FAIL=0, 500 of 500 images ok, 0 mismatches summed
over every layer of every image, 48,964 s.

Coverage bins (the BINS line in `sb500.log`): 43 bins hit; all 30 named bins hit, including
saturation at 127 in each layer and every digit 0 to 9; 0 bin errors. Bins count FSM states and
state changes, weight-stream stalls, AXI addresses read and written, saturation per layer and the
digit.
