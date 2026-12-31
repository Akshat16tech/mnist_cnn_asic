# IR drop and power, failed 1: reported IR drop assumes an ideal supply on every top strap, 2026-09-29

Entry:    IR drop with an ideal supply (docs/journal/DEBUG_JOURNAL.md), classed major failure
Date:     2026-09-29
Record:   docs/journal/DEBUG_JOURNAL.md, entry D-040, quoted below (other entries named in [brackets])
Final:    ir_power_passed

## Result
Symptom: run 8 reports worst-case IR drop 0.164 mV (0.01%) on VDD at nom_tt for a design drawing about 23 mW.

## Cause
OpenLane's irdrop.tcl runs with VSRC_LOC_FILES unset, so OpenROAD places voltage sources across the top power layer, as if a chip-level grid fed every strap; it uses the nominal SPEF and default switching activity. The number is valid only for that assumption.

## Change
Open: repeat on run 10 with sources only at the core edge, and with electromigration enabled (the tech LEF has DC and AC current-density limits; analyze_power_grid has -enable_em). (added) Closed by the IR re-measurement, see plot.png.

## Full entry from the record

Symptom: run 8 reports worst-case IR drop 0.164 mV (0.01%) on VDD at nom_tt for a design drawing about 23 mW. OpenLane's irdrop.tcl runs with VSRC_LOC_FILES unset, so OpenROAD places voltage sources across the top power layer, as if a chip-level grid fed every strap; it uses the nominal SPEF and default switching activity. The number is valid only for that assumption. Open: repeat on run 10 with sources only at the core edge, and with electromigration enabled (the tech LEF has DC and AC current-density limits; analyze_power_grid has -enable_em).

## Files

tool.png   real lines of the PDNSim re-measurement that closed this entry: worst drop per net under the strap and edge-fed source models
plot.svg   worst static IR drop on the signoff database under three supply models, from the IR re-measurement entry
plot.png   same plot, 300 dpi

## Source

| file | taken from | sha256 |
|---|---|---|
| plot.svg | drawn from docs/journal/DEBUG_JOURNAL.md: 0.162, 0.150, 0.773, 0.767 mV (IR re-measurement entry) | 3a8255ba1a3dadad |
| ir_em_summary.txt | repo at 3a3fd70: docs/evidence/ir_em_eco2_2026-09-30/ir_em_summary.txt | 33058bc5cd8dac19 |
| tool.png | rendered from the lines above | 99fe3763da4cad15 |
| record entry text | repo at 3a3fd70: docs/journal/DEBUG_JOURNAL.md | bbd1d4ce2b41395d |
