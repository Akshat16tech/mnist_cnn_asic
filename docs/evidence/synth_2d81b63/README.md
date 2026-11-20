# synth_2d81b63

This folder had no README. The lines below are what the repo already records about it.

## Where the docs cite it

- docs/DECISIONS.md line 386: **Closure numbers (2026-09-27).** Decision: stream the weights. The host streams all 14,344 weight bytes (3,586 AXI writes) per image into a 2 KB window over two sky130_sram_1kbyte_1rw1r_8x1024_8 banks (weight_buffer.v);
- docs/history/RESULTS_2026-09-24.md line 34: Run p18_synth_2d81b63, netlist sha256 cb9a875a..., 30,056 cells, 320,835 um2
- docs/history/RESULTS_2026-09-24.md line 35: (docs/evidence/synth_2d81b63/summary.txt).
- docs/history/RESULTS_2026-09-24.md line 37: Eight memories are built from logic (listed in docs/evidence/synth_2d81b63/summary.txt). Six are small register files that are meant to
- docs/history/RESULTS_2026-09-24.md line 50: docs/evidence/synth_2d81b63/summary.txt, +13.27 from docs/evidence/fsm_encoding_ab_2026-09-23.txt).

## Files

- chk.rpt (124 bytes)
- stat.rpt (3683 bytes)
- summary.txt (1649 bytes)
- yosys-synthesis.log.gz (798807 bytes)
