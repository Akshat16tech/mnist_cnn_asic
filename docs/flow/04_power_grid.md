# Power grid

One supply, VDD and VSS, reaches every cell and all 11 SRAMs. The power check of the flow finds both nets fully connected ([pdn_summary_s2b_2026-11-21](../evidence/pdn_summary_s2b_2026-11-21)). How much voltage the grid loses is on [page 09](09_power_ir.md).

![met4 and met5 straps by net](../figures/04_power_grid/01_fig_pdn_overview_s2b.png)

## The grid

| Part | Layer | Width, um | Pitch, um |
|---|---|---|---|
| Rails under the cells | met1 | 0.48 | one per row edge |
| Vertical straps | met4 | 3.0 | 40 |
| Horizontal straps | met5 | 3.0 | 40 |

There is no ring around the core. Where a met4 strap crosses a rail there is a stack of vias from met1 to met4: 7,680 stacks on VDD and 7,609 on VSS ([pdn_summary_s2b_2026-11-21](../evidence/pdn_summary_s2b_2026-11-21)).

The 40 um pitch was set by hand early in the project, and no calculation from that time exists. The measurements made since support it: the static drop is 3.99 mV against a 30 mV share, and the most loaded via carries 26.9 % of its current limit ([ir_budget_s2b_2026-11-19](../evidence/ir_budget_s2b_2026-11-19), [pg_checks_s2b_2026-12-22](../evidence/pg_checks_s2b_2026-12-22)).

The straps cost routing tracks. They block this share of the tracks, with the spacing next to a strap counted and the blockage of the SRAMs left out ([grid_power_measures_s2b_2026-12-28](../evidence/grid_power_measures_s2b_2026-12-28)):

| Layer | Track pitch, um | Tracks | Blocked by straps |
|---|---|---|---|
| met4 | 0.92 | 2,265 | 8.2 % |
| met5 | 3.40 | 605 | 39.3 % |

A wider pitch gives tracks back and loads each strap more. This is a hand calculation for one met5 strap at max_ff, 27.02 mA over the core, fed from both ends:

| Pitch, um | Current per strap, mA | Drop in the strap, mV | Current at each end, share of the 2.49 mA via limit |
|---|---|---|---|
| 40 | 0.542 | 1.302 | 10.9 % |
| 60 | 0.813 | 1.953 | 16.3 % |
| 80 | 1.084 | 2.605 | 21.8 % |
| 120 | 1.626 | 3.907 | 32.7 % |
| 153.6 | 2.082 | 5.001 | 41.8 % |
| 200 | 2.710 | 6.512 | 54.4 % |

The calculation covers the met5 strap alone. The IR run on the whole grid gives 1.989 mV on VDD at 40 um, and its most loaded via is at 26.9 % of the limit, so the table compares pitches and does not replace that run. No other pitch was built on this layout.

## Getting power into the SRAMs

The SRAM brings its supply out on a ring of met3 and met4. Its layout blocks met1 to met4 almost everywhere, so met5 is the one layer that can cross it. The core met4 straps stop at the 10 um halo of each SRAM, and the met5 straps run over the top and drop onto the met4 part of the ring ([pd_details_s2b_2026-11-26](../evidence/pd_details_s2b_2026-11-26)).

![Corner of one SRAM, with the vias from the met5 straps onto its met4 ring](../figures/04_power_grid/02_fig_crop_pdn_landing_weight0_s2b.png)

Counted in the final layout, the 11 SRAMs have 242 VDD and 252 VSS vias, or 22 to 24 per net and macro. Each is a single cut, so each is also a place where current concentrates; the worst of them is inside its limit, as above. The count per SRAM is in [pg_checks_s2b_2026-12-22](../evidence/pg_checks_s2b_2026-12-22).

## What came up

The grid tool first gave 59 warnings about shapes without a via, because the SRAMs were not aligned to the cell rows. Moving the macros onto the rows took the count to 0, and the logs of the final run have none ([FLOORPLAN.md](../FLOORPLAN.md)).

The second finding is open. The step that generates the grid does not always write the same file from the same inputs: repeat runs gave at least 10 variants. With the hash seed of Python fixed, the file repeats; how the seed reaches the file was not determined. The layout has one of these variants, and all checks ran on that one. A new run can give another, so the next revision fixes the seed before the first run ([rebuild_compare_s2b_2026-11-28](../evidence/rebuild_compare_s2b_2026-11-28)).

The project's grid script adds one connect command to the script that OpenLane ships. With one seed, the two scripts give files that differ in 11 shapes at one met4 strap. The file of the shipped script is one that repeat runs of the project's script had also written, so the command has no effect that can be told from the variation above ([pdn_stock_2026-12-28](../evidence/pdn_stock_2026-12-28)).

## For a parent chip

The block has no pads and no ring. It expects its met5 straps to be fed from the outside, and the voltage drop numbers assume 210 sources: 200 at the strap ends on the left and right core edges and 10 further in. A parent that feeds fewer of them has to repeat the analysis ([pdn_summary_s2b_2026-11-21](../evidence/pdn_summary_s2b_2026-11-21), [ir_em_s2b_210_2026-11-28](../evidence/ir_em_s2b_210_2026-11-28)).

In the LEF the met5 straps end 30.12 um from the west edge of the block and 30.40 um from the east edge. The met4 straps end 32.40 um from the south edge and 31.92 um from the north edge. A parent bridges that gap to feed them.

![The block as a parent chip sees it, from the LEF](../figures/03_floorplan/10_fig_lef_view_s2b.png)
