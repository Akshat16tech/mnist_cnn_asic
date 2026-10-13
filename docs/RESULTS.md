# Results

State of the design on 2026-09-26. Every number points to a tracked file in this repo.
Since 2026-10-08 the signoff clock is 19 ns on p63_19ns_eco (docs/evidence/signoff_audit_2026-10-13); numbers on this page are the 2026-09-26 state at 30 ns unless a line says otherwise.
The previous version of this page, as of 2026-09-24 (nine-macro design), is docs/history/RESULTS_2026-09-24.md.

## Design

INT8 CNN: conv 3x3x1x8, max pool, conv 3x3x8x16, max pool, FC 400x32, FC 32x10, argmax.
14,344 weights. Five MAC units, AXI4-Lite, one clock (19 ns at signoff; 30 ns on 2026-09-26), eleven
sky130_sram_1kbyte_1rw1r_8x1024_8 macros: eight feature banks, the image buffer and two
weight banks. The host streams all 14,344 weight bytes per image over AXI (3,586 32-bit
writes at address 0x4) into the two weight banks, used as one 2,048-byte circular window
(DECISIONS.md DEC-02). OpenLane 2.3.10, sky130A, open_pdks 0fe599b2.

## Function

| Check | Result | Evidence |
|---|---|---|
| RTL vs labels, first 500 test images, final RTL d4b43f6 | 497/500, misses 340, 449, 460 | docs/evidence/weights_sram_exit_2026-09-26/src/regression_500_d4b43f6.log |
| RTL vs the Python INT8 model, same 500 | 500/500 agree, 0 SRAM read/write collision warnings | same file |
| INT8 model, all 10,000 test images, current weights | 9,903/10,000 (99.03%) | docs/evidence/accuracy_int8_10k_2026-09-24/summary.txt |
| Gate-level sim, first 10 images | 10/10 on the phase 1 netlist cb9a875a only; not yet run on the current netlist | docs/evidence/gls_2d81b63/gls_10img_results.txt |

The three RTL misses are misclassifications by the quantized model itself; the RTL
matches the model image for image. Streaming the weights costs 15,465 clocks per image
(DECISIONS.md DEC-02).

The FP32 model scored 99.03% on 2026-07-27, with the weights that commit 0ae198d
replaced on 2026-08-05 (docs/history/accuracy_report_2026-07-27.txt). It is not
comparable to the INT8 figure above and has not been re-measured, because the only
script that computes it, model/quantize.py, also rewrites the weight files.

## Synthesis

Current netlist 027c3a48 (final RTL d4b43f6): 22,929 cell instances including the 11
SRAM macros (docs/evidence/floorplan_2026-09-26/src/chain10.log; sha256 in
forensics/netlist_sha256.csv). Moving the weights from a synthesized ROM to SRAM took
synthesis from 30,056 to 22,164 instances and from 320,835 to 241,849 um2, measured on
the first SRAM netlist a44935c1 (docs/evidence/weights_sram_2026-09-26/summary.txt).
Text-only RTL edits later moved the count by 2.2% with the same function, so cell counts
cannot attribute changes smaller than that (DECISIONS.md DEC-02).

## Equivalence, RTL vs netlist

Run on the phase 1 netlist cb9a875a, not on the current one: 129 partitions, 75 proved,
53 unknown, 1 stopped at the memory limit, 0 not equivalent
(docs/evidence/eqy_2d81b63/summary.txt). The current netlist has no equivalence or
gate-level result yet; that is part of post-route verification.

## Floorplan and global routing

Chosen floorplan: die 2,200 x 2,200 um, macros in a ring with the weight banks and image
buffer in the right column (pnr/openlane/config_w11_die2200_fn.json at 7178e6d; choice
and the candidates it beat in docs/evidence/floorplan_2026-09-26/decision_die2200.md).
Run p3_die2200_7178e6d, through OpenROAD.STAMidPNR-3, at nom_tt_025C_1v80 with
estimated wire RC (docs/evidence/floorplan_2026-09-26/src/chain10.log, forensics/ledger.csv):

| Measure | Value |
|---|---|
| Global-route overflow | 0 |
| Global-route demand / wirelength | 188,251 / 1,799,589 um |
| Nets longer than 1,100 um | 40, 6.75% of demand |
| Antenna nets before / after repair | 175 / 7 (475 diodes) |
| Missing met4-met5 PDN vias (PDN-0110) | 0 |
| Setup / hold worst slack | 11.6466 ns / 0.1337 ns |
| Utilization, macros plus cells | 55.12% |

Guide density maps for the candidates are in docs/evidence/floorplan_2026-09-26/.

## Not done yet

No detailed routing yet, so no DRC, LVS, SPEF, signoff STA, IR drop or GDS. The
nine-macro design never finished detailed routing either; FINDINGS.md has that analysis.
Open on the chosen floorplan: 228 max-slew violations on SRAM address pins and 20
max-fanout violations, recorded with their measurements in
docs/evidence/floorplan_2026-09-26/sram_slew_open_issue.md and scheduled for signoff.
All timing is TT only: the SRAM macro ships a single TT Liberty file, and STA_CORNERS
lists only tt_025C_1v80 corners.

DECISIONS.md records decisions and retractions, FINDINGS.md the routing-failure
analysis, and HARNESS.md how the tests run.
