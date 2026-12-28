# Spread of the flow around 15.5 ns, s2b

Seven flow runs at or near 15.5 ns give 0.5531 to 0.9221 ns of setup slack at max_ss, adjusted to 15.5 ns. That range of 0.369 ns is the run-to-run spread of the flow.

spread.tsv has nine runs: the parent run p119_final_t1550, and eight made on 21 December 2026 with the OpenLane 2.3.10 flow in a clone at tag signoff-15p5ns-s2b, with the clock period or the placement density changed. None has the post-route ECO, so the slew and antenna counts are those before it, and no signoff check was run on the runs at 15.0 and 14.5 ns. config_changes.txt and sdc_changes.txt have the changes, inputs.txt the hashes of the starting files.
