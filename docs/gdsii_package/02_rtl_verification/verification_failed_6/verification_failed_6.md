# RTL verification, failed 6: CI failed at checkout inside the OpenLane image, 2026-10-22

Entry:    CI failed at checkout in the OpenLane image (docs/journal/DEBUG_JOURNAL.md), classed minor failure / method error
Date:     2026-10-22
Record:   docs/journal/DEBUG_JOURNAL.md, entry D-070, quoted below (other entries named in [brackets])
Final:    verification_passed

## Result
No step after checkout ran.

## Cause
The synthesis workflow ran the whole job inside the openlane2 image. GitHub's runner starts its own Node inside the job container for actions such as checkout, and in this image that failed at once: `exec /__e/node24/bin/node: no such file or directory`.

## Change
The workflow now runs on the runner itself. Checkout, cache and artifact upload run there, and volare and OpenLane run in the pinned image through `docker run --rm --user "$(id -u):$(id -g)" -e HOME=/tmp`, with the PDK in /home/runner/pdk (904d216). GitHub run 39658578253 then passed with 2,753 flip-flops and RESULT PASS.

## Full entry from the record

The synthesis workflow ran the whole job inside the openlane2 image. GitHub's runner starts its own Node inside the job container for actions such as checkout, and in this image that failed at once: `exec /__e/node24/bin/node: no such file or directory`. No step after checkout ran.

The workflow now runs on the runner itself. Checkout, cache and artifact upload run there, and volare and OpenLane run in the pinned image through `docker run --rm --user "$(id -u):$(id -g)" -e HOME=/tmp`, with the PDK in /home/runner/pdk (904d216). A local run of the same commands passed first; GitHub run 39658578253 then passed with 2,753 flip-flops and RESULT PASS.

## Files

tool.png   real lines of the CI workflow after the fix: tools run in the image through docker run, checkout runs on the host
plot.svg   not drawn: the record gives no before and after pair to plot

Failing CI log: on GitHub only, not kept locally.

## Source

| file | taken from | sha256 |
|---|---|---|
| synth.yml | repo at 3a3fd70: .github/workflows/synth.yml | 24e570f4e760a00d |
| record entry text | repo at 3a3fd70: docs/journal/DEBUG_JOURNAL.md | bbd1d4ce2b41395d |
