# SRAM SPICE cost probe: the cheaper deck still does not finish 6 ns in 2 h (2026-10-02)

Question: after the flat 45 ns transient of the whole macro gave no measurement
(sram_spice_feasibility_2026-10-01), does a cheaper deck make one read arc affordable on this
laptop, meaning under 1 h and 2 GB?

Setup: the deck is the committed arc_tt.sp (identical sha256) with two changes
(deck_diff_vs_arc_tt.txt): .tran 5p 45n becomes .tran 50p 6n (r50_06) or 50p 11n (r50_11),
and the three .meas lines are removed. A 50 ps step lets ngspice choose larger steps where
nothing switches; 6 ns covers about half of one read. Same PDK netlist and models, TT 1.8 V
25 C, ngspice-36, one thread. probe.sh runs the decks in runs.txt in order under
ulimit -v 3000000 (kB) and timeout 7200 s each, samples ngspice memory once a minute
(mem.log) and writes result.csv; launched under the AC and keep-awake guard (guard/).

Result: r50_06 did not finish. timeout stopped it (rc 124, r50_06.time); wall time 7,464 s
(ngspice exited 264 s after the 7,200 s limit), user time 7,150.64 s, peak resident memory
1,246,988 kB. Resident memory was 684,960 kB after one minute and 1,243,912 kB at 7,142 s
(mem.log): it again grew with simulated time. The batch log has no progress lines, so how far
the 6 ns transient got is unknown.

r50_11 started at 12:46:51 and was stopped by hand at about 12:50, because r50_06 had already
answered the question; it has no result row and an empty time file (not kept). s05_06 and
s05_11 (5 ps step) were written but never run.

Reading: half a read arc takes more than 2 h, so one full arc cannot meet 1 h and 2 GB with
a flat transient of the whole macro. SS and FF timing for this SRAM will come from a netlist
trimmed to the accessed rows and columns, calibrated against the vendor TT number (clk0 fall
to dout 0.392 ns at 0.0069 pF), not from the full macro.

Files: probe.sh, runs.txt, the four decks, deck_diff_vs_arc_tt.txt, r50_06.log, r50_06.time,
r50_11.log, result.csv, mem.log, guard/ (guard, watcher, power-watch and launcher logs),
MANIFEST.sha256.
