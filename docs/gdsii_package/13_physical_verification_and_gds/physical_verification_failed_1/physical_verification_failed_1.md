# Physical verification and GDS, failed 1: Magic DRC signoff method: full standard-cell views with SRAM abstracts

Entry:    Magic DRC signoff method (docs/DECISIONS.md), classed major failure
Date:     2026-09-27
Record:   docs/DECISIONS.md, entry LIM-17, quoted below (other entries named in [brackets])
Final:    physical_verification_passed

## Result
Magic DRC on the DEF with LEF views (OpenLane default when MAGIC_DRC_USE_GDS is false) reported 2,560 nwell.4 errors that are an artifact: the tap cell's LEF view has nwell but no N+ tap layers (docs/evidence: run so_2064a48 64-magic-drc).

## Cause
Magic DRC on the full GDS flags 9.67M+ boxes on 6 rules, all inside the 11 vendor SRAM arrays and none at their edges or in the standard-cell area (docs/evidence/magic_drc_fullgds_partial_2026-09-27), and on this 6 GB machine it swaps past 12 GB.

## Change
The signoff Magic DRC is therefore the hybrid run: standard cells from full .mag views, SRAMs from LEF. On run so_2064a48 it reports 0 (docs/evidence/magic_drc_hybrid_run5_2026-09-28). The SRAM interiors rest on the vendor's verification; their boundaries with the routing are covered by KLayout DRC on the full GDS (0) and the location split above.

## Full entry from the record

Magic DRC on the DEF with LEF views (OpenLane default when MAGIC_DRC_USE_GDS is false) reported 2,560 nwell.4 errors that are an artifact: the tap cell's LEF view has nwell but no N+ tap layers (docs/evidence: run so_2064a48 64-magic-drc). Magic DRC on the full GDS flags 9.67M+ boxes on 6 rules, all inside the 11 vendor SRAM arrays and none at their edges or in the standard-cell area (docs/evidence/magic_drc_fullgds_partial_2026-09-27), and on this 6 GB machine it swaps past 12 GB. The signoff Magic DRC is therefore the hybrid run: standard cells from full .mag views, SRAMs from LEF. On run so_2064a48 it reports 0 (docs/evidence/magic_drc_hybrid_run5_2026-09-28). The SRAM interiors rest on the vendor's verification; their boundaries with the routing are covered by KLayout DRC on the full GDS (0) and the location split above.

## Files

tool.png   real lines from the evidence files the entry cites, with line numbers
plot.svg   Magic DRC counts for the LEF, full-GDS and hybrid runs
plot.png   same plot, 300 dpi

## Source

| file | taken from | sha256 |
|---|---|---|
| plot.svg | drawn from docs/DECISIONS.md entry text, values: 2,560, 9.67M | 50b79885a0d68626 |
| record entry text | repo at 3a3fd70: docs/DECISIONS.md | 182c321d3d1a4777 |
| README.md | repo at 3a3fd70: docs/evidence/magic_drc_fullgds_partial_2026-09-27/README.md | 6f5abe5d8d67fcd6 |
| summary.txt | repo at 3a3fd70: docs/evidence/magic_drc_fullgds_partial_2026-09-27/summary.txt | 1622b697543d11c0 |
| README.md | repo at 3a3fd70: docs/evidence/magic_drc_hybrid_run5_2026-09-28/README.md | b23d4bc34728f512 |
| drc_violations.magic.rpt | repo at 3a3fd70: docs/evidence/magic_drc_hybrid_run5_2026-09-28/drc_violations.magic.rpt | f58e659b5da9f6b1 |
| summary.txt | repo at 3a3fd70: docs/evidence/magic_drc_hybrid_run5_2026-09-28/summary.txt | 506ebe359b322b8f |
