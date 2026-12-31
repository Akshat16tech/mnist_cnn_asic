# Synthesis and constraints, failed 3: The netlist is pinned by an unused wire

Entry:    netlist pinned by an unused wire (docs/DECISIONS.md), classed minor failure / method error
Date:     2026-09-25
Record:   docs/DECISIONS.md, entry LIM-07, quoted below (other entries named in [brackets])
Final:    synthesis_passed

## Result
rtl/top/mnist_cnn_top.v keeps `wire pool_done_sig;`, which is undriven and unused. Deleting it moves synthesis from netlist cb9a875a (30,056 cells, 320,835.21 um2) to 3667bf22 (30,382 cells, 324,656.37 um2): 326 more cells and 1.19% more area from an edit with no logical effect.

## Cause
The wire stays so the EQY result, the 10-image gate-level simulation and the fp_base_707e3eb baseline, all measured on cb9a875a, stay valid through the floorplan sweep (docs/evidence/eqy_2d81b63/summary.txt, docs/evidence/gls_2d81b63/gls_10img_results.txt, analysis/ledgers/ledger.csv). What it shows: one edit with no logical effect moved area by 1.19%, so an area delta of that size between two RTL versions is not evidence that the RTL got better.

## Change
Closed 2026-09-26: the RTL now synthesizes to netlist 027c3a48d312 (22,929 cells, run p3_die2200_rsz_8e8feb4), so the pin has ended. Removed 2026-10-01 on the address-rewrite branch. On this RTL (shared requantizer, 9e93084) the synthesized netlist is byte-identical with and without the wire (sha256 a2866b8e), and so is worst setup slack at a 20 ns clock, -2.446 ns (docs/evidence/phase2_noise_20ns_2026-10-01, runs p2n_before_20ns and p2n_after_20ns).

## Full entry from the record

rtl/top/mnist_cnn_top.v keeps `wire pool_done_sig;`, which is undriven and unused.
Deleting it moves synthesis from netlist cb9a875a (30,056 cells, 320,835.21 um2) to
3667bf22 (30,382 cells, 324,656.37 um2): 326 more cells and 1.19% more area from an
edit with no logical effect. The wire stays so the EQY result, the 10-image
gate-level simulation and the fp_base_707e3eb baseline, all measured on cb9a875a,
stay valid through the floorplan sweep (docs/evidence/eqy_2d81b63/summary.txt,
docs/evidence/gls_2d81b63/gls_10img_results.txt, analysis/ledgers/ledger.csv).

What it shows: one edit with no logical effect moved area by 1.19%, so an area delta
of that size between two RTL versions is not evidence that the RTL got better. The
pin ends at the next RTL change, which re-synthesizes and re-runs EQY and GLS.
Evidence: docs/evidence/netlist_pin_pool_done_sig_2026-09-25.txt.

Closed 2026-09-26: the RTL now synthesizes to netlist 027c3a48d312 (22,929 cells, run
p3_die2200_rsz_8e8feb4), so the pin has ended. EQY and gate-level simulation must be rerun on
the new netlist in post-route verification.

Removed 2026-10-01 on the address-rewrite branch. On this RTL (shared requantizer, 9e93084)
the synthesized netlist is byte-identical with and without the wire (sha256 a2866b8e), and so
is worst setup slack at a 20 ns clock, -2.446 ns (docs/evidence/phase2_noise_20ns_2026-10-01,
runs p2n_before_20ns and p2n_after_20ns). The 326-cell figure above stays as the measurement
on the cb9a875a-era RTL.

## Files

tool.png   real lines from the evidence files the entry cites, with line numbers
plot.svg   cells and area with and without the unused wire
plot.png   same plot, 300 dpi

## Source

| file | taken from | sha256 |
|---|---|---|
| plot.svg | drawn from the record entry text (repo a1b6486), values: 30,056 / 30,382 cells; 320,835.21 / 324,656.37 um2 | 5bbc19dbdf5701a1 |
| record entry text | repo at 3a3fd70: docs/DECISIONS.md | 182c321d3d1a4777 |
| summary.txt | repo at 3a3fd70: docs/evidence/eqy_2d81b63/summary.txt | 383ad96619f006e5 |
| gls_10img_results.txt | repo at 3a3fd70: docs/evidence/gls_2d81b63/gls_10img_results.txt | 26fefda81806ac9c |
| netlist_pin_pool_done_sig_2026-09-25.txt | repo at 3a3fd70: docs/evidence/netlist_pin_pool_done_sig_2026-09-25.txt | 12b65069eb42cd81 |
| README.md | repo at 3a3fd70: docs/evidence/phase2_noise_20ns_2026-10-01/README.md | 0bb70bbc0b39d304 |
| progress.csv | repo at 3a3fd70: docs/evidence/phase2_noise_20ns_2026-10-01/progress.csv | 3bc02acdd3d5a620 |
| runs.log | repo at 3a3fd70: docs/evidence/phase2_noise_20ns_2026-10-01/runs.log | 95523132df92fde5 |
