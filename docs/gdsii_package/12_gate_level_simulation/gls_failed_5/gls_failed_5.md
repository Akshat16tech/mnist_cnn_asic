# Gate-level simulation, failed 5: SDF gate-level simulation passes at max_ss and min_ff after four simulator workarounds; zero-delay simulation of the same models gives X, 2026-10-05

Entry:    SDF gate-level simulation with four simulator workarounds (docs/journal/DEBUG_JOURNAL.md), classed major failure
Date:     2026-10-05
Record:   docs/journal/DEBUG_JOURNAL.md, entry D-056, quoted below (other entries named in [brackets])
Final:    gls_passed

## Result
Symptom: no gate-level run had ever used real delays (every earlier run compiled the cell models -DFUNCTIONAL with unit delay), and the installed simulators cannot check timing (Icarus ignores $setuphold; Verilator has no SDF).

## Cause
Four problems were found, each reproduced on a toy: CVC ignores the delayed arguments of $setuphold, so the sky130 flops never clock (a patched library copy ties 480 *_delayed nets); its -v reader misreads UDP edge entries (primitives.v compiled as a source); `default_nettype none stays in force across files (netlist compiled first); and its SDF reader rejects escaped instance names with bit-selected ports and then silently drops the rest of the file, with no failing exit code (22 escaped instance names renamed in copies of the netlist and SDF). Without SDF the patched models give digit X (zero-delay race: first spec-only X at 254,986 ns, 72,698 known-to-X events); with the max_ss SDF the same models give the right digit.

## Change
OSS-CVC was built from source. Result: image 0 matches the golden digit at max_ss and min_ff with 0 X reads and 0 timing violations; a 25 ns canary gives 0 violations because image 0 never exercises STA's four failing endpoints (latest measured D arrival 15.9 ns against 24.7 ns allowed); a 12 ns canary fires setup violations with SDF limits (53,243 in 3 min), on a path the SRAM behavioural model makes 2.576 ns slower than the Liberty arc. Follow-up (2026-10-05): images 340, 449 and 460, the INT8 golden model's own misses, also give the golden digit (3, 5, 9) at max_ss and min_ff with 0 X reads and 0 timing violations, 929 to 1,401 s each (docs/evidence/sdf_gls_cvc_images_2026-10-05). Four images per corner now pass; this supersedes the "one image per corner" limit above.

## Full entry from the record

Symptom: no gate-level run had ever used real delays (every earlier run compiled the cell models -DFUNCTIONAL with unit delay), and the installed simulators cannot check timing (Icarus ignores $setuphold; Verilator has no SDF). OSS-CVC was built from source. Four problems were found, each reproduced on a toy: CVC ignores the delayed arguments of $setuphold, so the sky130 flops never clock (a patched library copy ties 480 *_delayed nets); its -v reader misreads UDP edge entries (primitives.v compiled as a source); `default_nettype none stays in force across files (netlist compiled first); and its SDF reader rejects escaped instance names with bit-selected ports and then silently drops the rest of the file, with no failing exit code (22 escaped instance names renamed in copies of the netlist and SDF). Without SDF the patched models give digit X (zero-delay race: first spec-only X at 254,986 ns, 72,698 known-to-X events); with the max_ss SDF the same models give the right digit. Result: image 0 matches the golden digit at max_ss and min_ff with 0 X reads and 0 timing violations; a 25 ns canary gives 0 violations because image 0 never exercises STA's four failing endpoints (latest measured D arrival 15.9 ns against 24.7 ns allowed); a 12 ns canary fires setup violations with SDF limits (53,243 in 3 min), on a path the SRAM behavioural model makes 2.576 ns slower than the Liberty arc. Evidence: docs/evidence/sdf_gls_cvc_2026-10-05.

Follow-up (2026-10-05): images 340, 449 and 460, the INT8 golden model's own misses, also give the golden digit (3, 5, 9) at max_ss and min_ff with 0 X reads and 0 timing violations, 929 to 1,401 s each (docs/evidence/sdf_gls_cvc_images_2026-10-05). Four images per corner now pass; this supersedes the "one image per corner" limit above. The testbench and run script changed only to take the image number, expected digit and image file as parameters.

## Files

tool.png   real lines from the evidence files the entry cites, with line numbers
plot.svg   X reads and result of image 0 without SDF and with the max_ss and min_ff SDF
plot.png   same plot, 300 dpi

## Source

| file | taken from | sha256 |
|---|---|---|
| result.csv | repo at 3a3fd70: docs/evidence/sdf_gls_cvc_2026-10-05/result.csv | 8b3d4967961b957b |
| plot.svg | drawn from result.csv, values: x_reads 1 / 0 / 0, digit x / 7 / 7 | c586bc07a33582f4 |
| record entry text | repo at 3a3fd70: docs/journal/DEBUG_JOURNAL.md | bbd1d4ce2b41395d |
| README.md | repo at 3a3fd70: docs/evidence/sdf_gls_cvc_2026-10-05/README.md | 1b60bd23308bffb1 |
| hashes.txt | repo at 3a3fd70: docs/evidence/sdf_gls_cvc_2026-10-05/hashes.txt | 81b8d1136630a94c |
| sdf_errors.txt | repo at 3a3fd70: docs/evidence/sdf_gls_cvc_2026-10-05/sdf_errors.txt | 15e7267df0e95b1c |
| README.md | repo at 3a3fd70: docs/evidence/sdf_gls_cvc_images_2026-10-05/README.md | b04e6dfd5df6ea7f |
| result.csv | repo at 3a3fd70: docs/evidence/sdf_gls_cvc_images_2026-10-05/result.csv | 0c26a25b8c358adb |
