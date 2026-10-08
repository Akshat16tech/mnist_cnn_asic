# Post-route ECO at 19 ns: SRAM address slew, clk1 slew and fanout (2026-10-08)

Base run p51_19ns (19 ns point of the period sweep, Phase 2 RTL, adopted floorplan). Every strike starts from the same
database, the input of detailed routing (43-openroad-resizertimingpostgrt), and uses the committed ECO scripts
scripts/eco/antenna_post_route.sh and .tcl (ac0d10c). Strikes 2 and 2b source insert.tcl just before legalization.
After the edit: full global route, full detailed route, antenna repair loops, signoff from Odb.RemoveRoutingObstructions
with the 19 ns SDC, hybrid Magic DRC, and 9-corner STA with the SS/FF SRAM estimate libraries plus two TT controls.
eco_tool_diffs.txt shows every line changed against the committed scripts and the signoff chain.

| | strike 1 (p61_19ns_eco) | strike 2 (p62_19ns_eco) | strike 2b (p63_19ns_eco) |
|---|---|---|---|
| edit | 217 driver swaps to buf_12 | + 63 buf_12 next to the failing address pins, clkbuf_16 at the g_sram[4]/clk1 driver-pin midpoint, net2620 split into 4 groups behind buf_8 | as strike 2, address list widened to 93 pins (strike-1 slew > 0.070 ns) |
| address pins above 0.077 ns (any corner) | 63 of 220, worst 0.119693 | 5 of 220, worst 0.078527 | 0 of 220, worst 0.073899 |
| clk1 max-slew violation | 1 (0.7716 ns) | 0 | 0 |
| max fanout violations | 1 (fanout2620, 36 vs 16) | 0 | 0 |
| setup, worst (max_ss) | +2.906 | +2.950 | +2.934 |
| hold, worst (max_ff) | +0.0379 | +0.0403 | +0.0458 (SS/FF SRAM estimate libraries; flow STA +0.0555) |
| half-cycle read slack (max_ss) | +3.389 | +3.121 | +3.085 |
| antenna repair loops to 0 / diodes | 2 / 567 | 3 / 569 | 2 / 566 |

Strike 2b zero checks: antenna nets and pins 0, KLayout DRC 0, LVS 0, Magic/KLayout XOR 0, route DRC 0, max cap 0,
max fanout 0, hybrid Magic DRC 0. Per-pin slews: sram_addr_slew_strike1.tsv, _strike2.tsv, _strike2b.tsv (worst of 9 corners).

## Limits of these numbers

- All 220 address pins are still above the vendor Liberty max_transition of 0.04 ns. 0.077 ns is the project target
  (D-060: 0.04 ns scaled by the 1.93 SS factor), not the vendor limit.
- This is not a local ECO. Legalization moved about 12,600 placed instances (12,760 placements only in the pre-ECO GDS,
  12,628 only in the post-ECO GDS, out of about 208,600 top-level instances including fill), and every net was re-routed.
  The full signoff above covers the result.
- The clk1 buffer adds clock latency on g_sram[4]. The in-memory estimate was +0.342 ns (placement RC); the routed
  increase was not measured separately. The half-cycle path now starts at g_sram[4] (3.115 ns clock network delay at
  max_ss). D-065's 0.192 ns allowance was computed on the old RTL; for this edit the guard was: setup and hold >= 0 at
  9 corners and a half-cycle slack drop no larger than the latency increase (3.389 to 3.085, 0.304 ns).
- Base-layer XOR against p51_19ns (xor_base_prepost.txt): nwell, diff, tap, poly, licon, nsdm and psdm have 0 polygons
  outside the changed instances (+0.5 um). li1 has 1,427 polygons (3.691 um2) outside them; all lie within 0.05 um of a
  changed mcon (xor_li1_mcon.txt), narrow side median 0.005 um: via landings moved by the re-route.

## Mistakes recorded

- Strike 1 prediction: at least 190 of the 217 swapped pins at or below 0.077 ns. Result: 63 pins stayed above. Upsizing
  cannot fix a driver 75 um or more from the pin; the failing pins had median driver distance 75 um vs 29 um passing.
- Strike 2 pin selection used a hard 0.077 ns cut on strike-1 slews. Five unbuffered pins at 0.0761 to 0.0770 ns crossed
  the target after the full re-route (largest drift +0.0017 ns). Strike 2b used a 0.070 ns cut.
