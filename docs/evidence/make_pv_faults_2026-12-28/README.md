# make pv stops when a check fails

| Case | Target | make |
|---|---|---|
| GDS of record | pv-hash | passes |
| another GDS | pv-hash | stops |
| metrics of the final run | pv-metrics | passes |
| metrics with one LVS error written in | pv-metrics | stops |
| two met2 squares 0.10 um apart | pv-klayout | stops, m2.2 in klayout_planted.xml |
| another GDS | pv | stops at the hash, no DRC starts |

pv-magic calls scripts/signoff/magic_drc_hybrid.sh, whose planted fault is in drc_canary_2026-10-01. These tests do not include a full make pv on the layout of record.

Files: results.txt and one log per case.
