# Synthesis and constraints, failed 5: synthesis ran Yosys 0.46 through an untracked host wrapper while deps.txt recorded 0.65, 2026-10-14

Entry:    untracked Yosys wrapper (docs/journal/DEBUG_JOURNAL.md), classed minor failure / method error
Date:     2026-10-14
Record:   docs/journal/DEBUG_JOURNAL.md, entry D-066, quoted below (other entries named in [brackets])
Final:    synthesis_passed

## Result
OpenLane 2.3.10 runs synthesis as `yosys -y <script.py>`. On the signoff laptop `/usr/local/bin/yosys` was a 242-byte wrapper (sha16 a4be6f5448183e0b) that sent `-y` calls to Yosys 0.46 (git sha1 e97731b9) in the openlane2 2.3.10 image, by tag, and every other call to the native Yosys 0.65+57 (9d0cdb855).

## Cause
The wrapper was not in the repo, so a fresh machine could not rebuild the netlist with the same tool. reproduce_19ns.sh recorded `yosys -V`, which takes the native route, so the three committed deps.txt files say 0.65. Measured: all 24 synthesis logs on disk, including the reproduction runs r19 and repro1, start with Yosys 0.46 (git sha1 e97731b9); a `-y` probe through the wrapper prints the same banner; the image tag resolves to digest sha256:37c3bd4ea0534a276cb2deb88d601044857bad2807b9bc5b36efe9d02c62624e.

## Change
Decision: the wrapper is tracked as scripts/tools/yosys_docker_wrapper.sh and pinned by digest (ecf5863). reproduce_19ns.sh stops before the flow unless `yosys -y` reports 0.46, records both routes in deps.txt and fails if the synthesis log does not show 0.46. The committed deps.txt files stay as recorded; docs/REPRODUCE.md says which line is wrong and why.

## Full entry from the record

OpenLane 2.3.10 runs synthesis as `yosys -y <script.py>`. On the signoff laptop `/usr/local/bin/yosys` was a 242-byte wrapper (sha16 a4be6f5448183e0b) that sent `-y` calls to Yosys 0.46 (git sha1 e97731b9) in the openlane2 2.3.10 image, by tag, and every other call to the native Yosys 0.65+57 (9d0cdb855). The wrapper was not in the repo, so a fresh machine could not rebuild the netlist with the same tool. reproduce_19ns.sh recorded `yosys -V`, which takes the native route, so the three committed deps.txt files say 0.65.

Measured: all 24 synthesis logs on disk, including the reproduction runs r19 and repro1, start with Yosys 0.46 (git sha1 e97731b9); a `-y` probe through the wrapper prints the same banner; the image tag resolves to digest sha256:37c3bd4ea0534a276cb2deb88d601044857bad2807b9bc5b36efe9d02c62624e.

Decision: the wrapper is tracked as scripts/tools/yosys_docker_wrapper.sh and pinned by digest (ecf5863). reproduce_19ns.sh stops before the flow unless `yosys -y` reports 0.46, records both routes in deps.txt and fails if the synthesis log does not show 0.46. The committed deps.txt files stay as recorded; docs/REPRODUCE.md says which line is wrong and why.

Evidence: docs/evidence/yosys_route_2026-10-14.

## Files

tool.png   real lines from the evidence files the entry cites, with line numbers
plot.svg   not drawn: the record gives no before and after pair to plot

## Source

| file | taken from | sha256 |
|---|---|---|
| record entry text | repo at 3a3fd70: docs/journal/DEBUG_JOURNAL.md | bbd1d4ce2b41395d |
| README.md | repo at 3a3fd70: docs/evidence/yosys_route_2026-10-14/README.md | 67574f777d2fddd2 |
| probe.txt | repo at 3a3fd70: docs/evidence/yosys_route_2026-10-14/probe.txt | 2726f19ae56e7b2b |
| synth_versions.txt | repo at 3a3fd70: docs/evidence/yosys_route_2026-10-14/synth_versions.txt | 1f6500d70bfe21d1 |
