# Placement, failed 1: one placement run is not a timing measurement, 2026-10-01

Entry:    placement noise in timing (docs/journal/DEBUG_JOURNAL.md), classed minor failure / method error
Date:     2026-10-01
Record:   docs/journal/DEBUG_JOURNAL.md, entry D-047, quoted below (other entries named in [brackets])
Final:    placement_passed

## Result
Symptom: the same synthesized netlist (byte-identical in every run) at a 20 ns clock, timed after global-route repair at ss_100C_1v60, gives worst setup -2.857 / -2.446 / -2.647 ns at placement density 39 / 40 / 41 %, TNS -15.199 / -12.545 / -12.888 ns. Only placement differs. Mean -2.650 ns, range 0.411 ns, standard deviation 0.206 ns; in all three the five worst endpoints are among the conv image-address flops _27194_ to _27199_.

## Cause
Density 40 is the best of the three, so comparing one run of a changed design against -2.446 ns would be biased against the change.

## Change
Rule from here: an RTL change is timed as the mean over the same three densities against -2.650 ns and counts as a gain only above 0.411 ns, and the image-address flops must leave the five worst endpoints.

## Full entry from the record

Symptom: the same synthesized netlist (byte-identical in every run) at a 20 ns clock, timed after global-route repair at ss_100C_1v60, gives worst setup -2.857 / -2.446 / -2.647 ns at placement density 39 / 40 / 41 %, TNS -15.199 / -12.545 / -12.888 ns. Only placement differs. Mean -2.650 ns, range 0.411 ns, standard deviation 0.206 ns; in all three the five worst endpoints are among the conv image-address flops _27194_ to _27199_. Density 40 is the best of the three, so comparing one run of a changed design against -2.446 ns would be biased against the change. Rule from here: an RTL change is timed as the mean over the same three densities against -2.650 ns and counts as a gain only above 0.411 ns, and the image-address flops must leave the five worst endpoints. A tree that removes one unused wire gives an identical netlist and the identical -2.446 ns: for a given netlist the flow is deterministic. Evidence: branch phase2-addr, docs/evidence/phase2_noise_20ns_2026-10-01 (b68db04).

## Files

tool.png   real lines from the evidence files the entry cites, with line numbers
plot.svg   worst setup and TNS at densities 39, 40 and 41 %
plot.png   same plot, 300 dpi

## Source

| file | taken from | sha256 |
|---|---|---|
| plot.svg | drawn from docs/journal/DEBUG_JOURNAL.md entry text, values: -2.857, -2.446, -2.647, -15.199, -12.545, -12.888, 39 / 40 / 41, -2.650, 0.411 | b9f4c7156571d709 |
| record entry text | repo at 3a3fd70: docs/journal/DEBUG_JOURNAL.md | bbd1d4ce2b41395d |
| README.md | repo at 3a3fd70: docs/evidence/phase2_noise_20ns_2026-10-01/README.md | 0bb70bbc0b39d304 |
| progress.csv | repo at 3a3fd70: docs/evidence/phase2_noise_20ns_2026-10-01/progress.csv | 3bc02acdd3d5a620 |
| runs.log | repo at 3a3fd70: docs/evidence/phase2_noise_20ns_2026-10-01/runs.log | 95523132df92fde5 |
