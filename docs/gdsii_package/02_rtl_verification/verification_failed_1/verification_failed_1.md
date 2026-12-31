# RTL verification, failed 1: The 99.02% INT8 accuracy described weights that no longer exist

Entry:    99.02 % INT8 accuracy described retired weights (docs/DECISIONS.md), classed major failure
Date:     2026-07-27
Record:   docs/DECISIONS.md, entry REF-05, quoted below (other entries named in [brackets])
Final:    verification_passed

## Result
The INT8 model scores 99.02% on the 10,000-image MNIST test set (the accuracy report generated 2026-07-27). Commit e78f847 changed the weights on 2026-08-05, and the report was not regenerated.

## Cause
Commit e78f847 changed the weights on 2026-08-05, and the report was not regenerated.

## Change
I measured the current weights on 2026-09-24 with the golden model, which matches the RTL bit for bit. It scores 9,903 of 10,000, 99.03 %, with 97 misses; the same images picked the epoch ([training epoch picked on the test set]).

## Full entry from the record

What I claimed. The INT8 model scores 99.02% on the 10,000-image MNIST test
set (the accuracy report generated 2026-07-27).

Commit e78f847 changed the weights on 2026-08-05, and the report was not regenerated. I
measured the current weights on 2026-09-24 with the golden model, which matches the RTL bit
for bit. It scores 9,903 of 10,000, 99.03 %, with 97 misses; the same images picked the epoch ([training epoch picked on the test set]).
The first 500 images reproduce the RTL regression exactly (497, misses
340, 449, 460). The FP32 figure was re-measured on 2026-10-28 without running
model/quantize.py, which rewrites the weight files: 9,903/10,000, 99.03 % ([training epoch picked on the test set]), the same as INT8
(docs/evidence/accuracy_fp32_10k_2026-10-28).

Evidence: docs/evidence/accuracy_int8_10k_2026-09-24/summary.txt. The old report
is docs/history/accuracy_report_2026-07-27.txt.

## Files

tool.png   real lines from the evidence files the entry cites, with line numbers
plot.svg   claimed and re-measured INT8 accuracy
plot.png   same plot, 300 dpi

## Source

| file | taken from | sha256 |
|---|---|---|
| plot.svg | drawn from the record entry text (repo a1b6486), values: 99.02 %, 99.03 % (9,903 of 10,000) | ae0acad79dabc1f4 |
| record entry text | repo at 3a3fd70: docs/DECISIONS.md | 182c321d3d1a4777 |
| README.md | repo at 3a3fd70: docs/evidence/accuracy_fp32_10k_2026-10-28/README.md | 748f7256e24f4888 |
| summary.txt | repo at 3a3fd70: docs/evidence/accuracy_fp32_10k_2026-10-28/summary.txt | f1b88399e8d0ba29 |
| summary.txt | repo at 3a3fd70: docs/evidence/accuracy_int8_10k_2026-09-24/summary.txt | 842f8d0474470005 |
