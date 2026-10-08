# Warnings triage of the signed-off 19 ns design (2026-10-09)

Runs: p51_19ns (steps 1 to 43 are part of the final database: synthesis to post-GRT repair) and p63_19ns_eco (the
post-route ECO and signoff, resumed from Odb.RemoveRoutingObstructions). Every unique warning and error, normalized
(numbers replaced by N), is in logs/*_unique.txt; the raw run-level logs are in logs/. No design action is needed.

| message | runs | class | reason and evidence |
|---|---|---|---|
| Max Slew violations (ss and tt corners) | both | waiver W-SLEW | All rows are SRAM address pins against the 0.04 ns Liberty limit; 0 rows on other pins at 9 corners (max_slew_by_corner.txt); worst 0.0739 ns, 0 above 0.077 ns (D-060) |
| 2224.49 Threshold-surpassing long wires found | both | waiver W-LONGWIRE | The number is the longest wire. 27 nets above WIRE_LENGTH_THRESHOLD 1000 um: 5 clock, 6 SRAM address, 16 other (long_wires.tsv). ERROR_ON_LONG_WIRE is false on purpose (report-only list) |
| Cell mnist_cnn_top has (32) output pins without antenna diffusion information | both | waiver W-TIEANT | Exactly the constant outputs s_rdata[31:4], s_rresp, s_bresp (32 of 41 outputs; outputs_without_antenna_diffusion.txt) |
| SRAM cell output/input pins without antenna information | p51 | waiver W-ANT | Vendor LEF; annotated in the post-route ECO; antenna 0 nets and 0 pins |
| 443 Lint warnings found | p51 | waiver W-LINT | 442 TIMESCALEMOD on flow-generated stubs and 1 UNUSEDSIGNAL (rq_prod_r[22:0], requantizer bits below the shift; synthesis keeps bits 23 to 50) (lint_summary.txt) |
| Unknown layer/datatype in boundary (all of error.log, 36 lines per run plus blank lines) | both | benign, upstream | Magic reading the OpenRAM bitcell boundary layer in the SRAM GDS (sram_bitcell_layer_steps.txt); KLayout DRC, LVS and XOR 0 |
| [STA-1140] SRAM library already exists | both | benign (already listed) | OpenLane reads the SRAM Liberty twice |
| [DRT] LEF58_ENCLOSURE with no CUTCLASS is not supported | p51 | benign | Router skips the rule; signoff DRC is 0 |
| [GRT-0097] No global routing found for nets | p51 | benign | Only in the mid-PnR STA steps before global routing (grt0097_steps.txt) |
| [RSZ-0065] max wire length less than 4100u increases wire delays | p51 | benign, by design | DESIGN_REPAIR_MAX_WIRE_LENGTH 1000 um on purpose |
| VSRC_LOC_FILES was not given a value | both | waiver W-IR | IR measured with stated source models (docs/evidence/ir_em_19ns_2026-10-08) |
| magic__drc_error__count not reported | both | run-specific | The resumed signoff skips Magic.DRC; hybrid Magic DRC 0 is in docs/evidence/eco_19ns_2026-10-08. Not added to known_benign.txt |
| GPL_CELL_PADDING is set | p51 | benign | Config choice; legalization and DRC clean |

Commit f22dad3 updates docs/WAIVERS.md (W-SLEW, W-IR, W-ANT status, W-LINT bound; new W-TIEANT, W-LONGWIRE) and adds the
benign patterns to scripts/known_benign.txt (the long-wire, max-slew and Magic-DRC-skipped lines stay visible).

Mistake recorded: the first long-wire count read 0 nets above 1000 um because wire_lengths.csv prints lengths of 1 mm
and more as "2.22449mm"; the parser skipped them. long_wires.tsv parses every unit and stops if any row is unparsed.
