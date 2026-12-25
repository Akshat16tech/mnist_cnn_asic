# Hold repair on the finished layout, with placement

Second trial after hold_repair_trial_s2b_2026-12-25, on copies of the final database at max_ff, OpenROAD ad808fd. The layout of record is unchanged. repair_timing -hold ran with a margin of 0.0693 ns, 0.005 ns above the worst slack, and inserted 2 dlygate4sd3_1 cells for 1 endpoint. detailed_placement and check_placement followed.

| Run | Before detailed_placement | detailed_placement | check_placement | Old cells moved |
|---|---|---|---|---|
| B | the layout as it is, with fill and decap cells | failed on 7 cells (DPL-0036) | failed, 7 overlaps (DPL-0033) | 1,405, up to 340.28 um |
| C | fill and decap cells removed | done | passed | 1, by 3.68 um |

Run B is not legal. Run C is a legal placement, but not a finished layout: the 2 new nets have no wires, the 2 nets of the moved cell no longer fit their wires, and all fill and decap cells are out. It would need routing, filling, extraction and signoff again.

The slack after the repair, +0.0784 ns of hold in both runs, is an estimate. The max SPEF was extracted before the repair and has no parasitics for the new buffer nets. report_parasitic_annotation says "Found 245 unannotated drivers." and "Found 2 partially unannotated drivers." The final layout has 243 unannotated driver pins at max_ss with the same SPEF (docs/VERIFICATION.md), so 2 of the 245 are likely the outputs of the 2 new cells. repair_timing also warns "no estimated parasitics. Using wire load models." (RSZ-0021).

Files: repair_trial2.sh is the script, trial2.tcl the OpenROAD commands, run_B.log and run_C.log the logs, inputs.sha256 the inputs.
