# Layer scoreboard on the s2b RTL

`tb/test_scoreboard` checks every feature-buffer write and the FC outputs against
`model/full_golden_model.py`, by RTL address: conv1 5,408 values, pool1 1,352, conv2 1,936,
pool2 400, the FC1 accumulators and 32 outputs, the FC2 logits, the digit, and
`w_loaded` = 14,344. Verilator 5.048.

| Run | Images | Result | Files |
|---|---|---|---|
| 20 images | 0 to 19 | PASS=1, 20 of 20 ok, 0 mismatches on every layer, 2,511 s | sb20.log, sb20.json, sb20.xml |
| Two images | 0 and 460 | PASS=1 | two_images.log, two_images.json, two_images.xml |
| Canary | 0, with one expected conv1 value raised by 1 | FAIL=1, conv1 mismatch 1, first entry [0, 10, 11] | canary.log, canary.json, canary.xml |

The 20-image run used the scoreboard before the coverage bins were added, so its log has
no BINS line.
