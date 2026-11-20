# Where the 19 ns rebuild first differs from the reference run (2026-10-12)

The one-command rebuild (docs/evidence/repro_19ns_2026-10-12, run r19 of e6cd21f) used the same RTL, the same 331-key
configuration and the same constraints as the reference full flow p51_19ns: after removing the two tree roots only
PNR_SDC_FILE and SIGNOFF_SDC_FILE differ, and those files are identical without comments. first_divergence.sh compared both runs
step by step (74 steps each, same names and order): the metrics in each step's state_out.json and the hashes of the
design-view files (odb, def, netlists, sdc, spef, gds, sdf; text files after removing the tree roots). first_divergence.out is
its output.

- Steps 01 to 33 are byte-identical in both runs: synthesis through detailed placement.
- First difference: 34-openroad-cts. Its def and odb differ while all 113 metrics are equal.
- First metric difference: 35-openroad-stamidpnr-1, switching power and total power. From 36-openroad-resizertimingpostcts
  the netlists differ and instance displacement too; every later difference descends from the clock tree.
- Thread settings are identical (DRT_THREADS, STA_THREADS and KLAYOUT_DRC_THREADS unset, KLAYOUT_XOR_THREADS 1), both
  runs had 4 CPUs, and neither configuration has a seed key, so every tool ran with its built-in default.
- Cause: untested hypothesis. Clock tree synthesis is not deterministic between runs on this setup. No single-thread
  or fixed-seed rerun was made (decision 2026-10-12). Not assessed: whether the step 34 def differs in placement
  coordinates or only in clock net topology.

## Tolerance for a rebuild

Pass/fail gates, not a band: every signoff check 0 (KLayout DRC, Magic DRC, LVS, XOR, antenna, route DRC, max cap,
max fanout), setup and hold at or above 0 at all 9 corners, and 0 of 220 SRAM address pins above 0.077 ns.
Observed in one rebuild (compare.txt, summary_diff.txt): worst setup max_ss -0.086 ns (2.934 to 2.848), worst hold
max_ff -0.0086 ns (0.0555 to 0.0468), diodes 566 to 567. All gates pass.

## Files

compare.txt, summary_diff.txt, repro.log and deps.txt are copies from the rebuild folder (also in
docs/evidence/repro_19ns_2026-10-12); first_divergence.sh and first_divergence.out are the step comparison.
