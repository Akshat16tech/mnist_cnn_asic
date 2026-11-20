# One-command reproduction of the 19 ns signoff database (2026-10-12)

`bash scripts/reproduce_19ns.sh ~/scratch/repro19`, run from the repo at e6cd21f, cloned that commit, recorded the tools
(deps.txt), ran the full flow at 19 ns (59 min), applied the strike 2b post-route ECO from scripts/eco/strike2b
(26 min; 217 swaps; antenna 24, 1, 0 after the route and two repair loops; 567 diodes), ran signoff from the ECO state
(33 min), hybrid Magic DRC (11 min) and the 11 STA runs (9 corners with the SS/FF SRAM estimate libraries, 2 TT
controls), then compared everything with the p63_19ns_eco evidence (docs/evidence/eco_19ns_2026-10-08). Start 11:31:25,
end 13:43:24 (repro.log). Verdict REVIEW: every gate holds, 15 non-timing metrics differ from p63 by more than 1 %.

## Gates (compare.txt)

- KLayout DRC, LVS, XOR, antenna, max cap, max fanout and route DRC equal to p63 (all 0). Hybrid Magic DRC COUNT 0.
- Flow STA setup and hold at or above 0 at all 9 corners. Worst setup max_ss 2.934 to 2.848 ns (-0.086); worst hold
  max_ff 0.0555 to 0.0468 ns (-0.0086). Estimate-library STA: half-cycle max_ss 3.085 to 3.126 ns; hold into SRAM
  max_ff 0.046 to 0.093 ns (sta/log, summary_diff.txt).
- SRAM address pins above 0.077 ns, any corner: 0 of 220 (worst 0.073899 in p63, 0.073884 here).
- 11 of 11 STA logs with results.

## Not reproduced exactly

Detailed routing is not bit-exact. Of 291 numeric metrics 96 differ and 6 are missing. Over 1 %: 9 clock-skew values,
mean instance displacement, the min_tt and nom_tt slew-violation counts (vendor 0.04 ns limit on SRAM pins; min_tt 85
to 80) and the route DRC counts of iterations 1, 2 and 5. The full-flow router stopped at iteration 5 here and at
iteration 8 in p63 (route__drc_errors__iter 6 to 8 missing). Timing values differ by up to 0.09 ns (compare.txt).

## Limits

- Same laptop and tool installs as p63 (OpenROAD, Yosys, OpenLane 2.3.10, Magic 8.3.489 in ~/tools, PDK 0fe599b2;
  deps.txt). Not shown on a second machine. antlr4 4.13.2 came from pip into the run folder (pip.log), not from the
  old pyfix folder.
- No CI. 6.3 stays open for the REVIEW items and CI (decision 2026-10-12).
- runs/resolved_diff_vs_p51_19ns.txt lists configuration differences of the reproduced full flow against p51_19ns
  (path values excluded). Layout databases are not committed (not_committed_sha256.txt).
