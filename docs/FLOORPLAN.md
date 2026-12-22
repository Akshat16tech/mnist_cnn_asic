# Floorplan

The floorplan of the layout of record, p119_final_t1550_s2b, from pnr/openlane/config_final_t1550.json. The 19 ns layout p63_19ns_eco used a different floorplan (a 3 x 4 macro grid on a 2,200 um die); its description is kept in docs/history/FLOORPLAN_19ns.md.

## Size

Die 2084.08 x 2058.56 um, core (30.36, 32.64) to (2053.44, 2026.40). Sizing is absolute: DIE_AREA and CORE_AREA set the size, so FP_CORE_UTIL has no effect. Standard cells take 295,468 um2 in s2b, 7.3 % of the 4,033,536 um2 core and 16.4 % of the core outside the 11 macros (final/metrics.json, pdn_summary_s2b_2026-11-21/pdn_census.log:1). The ring trial gave 16.3 % (D-072). Placement density target 40 %, tap-cell distance 13 um.

## Macros

11 SRAM macros (sky130_sram_1kbyte_1rw1r_8x1024_8, 455.3 x 446.46 um) in a ring on the core edges, with the logic in the middle. Macro halo 10 um horizontal and 10.69 um vertical. Lower-left corners in um:

| Macro | x | y | Orientation |
|---|---|---|---|
| feature bank 0 | 70.38 | 75.97 | N |
| feature bank 1 | 70.38 | 560.13 | N |
| feature bank 2 | 70.38 | 1,049.73 | N |
| feature bank 3 | 70.38 | 1,531.17 | FS |
| feature bank 4 | 1,558.02 | 75.97 | FN |
| feature bank 5 | 1,558.02 | 560.13 | FN |
| feature bank 6 | 1,558.02 | 1,049.73 | FN |
| feature bank 7 | 1,558.02 | 1,531.17 | S |
| image buffer | 1,061.22 | 1,531.17 | FS |
| weight bank 0 | 565.80 | 95.01 | N |
| weight bank 1 | 1,061.22 | 95.01 | N |

Feature banks 0 to 3 form the west column and 4 to 7 the east column. The image buffer sits in the top row and the two weight banks in the bottom row. scripts/floorplan/make_ring_variant.py writes these positions; the weight row and the image row are placed clear of the macro-halo strap lines (D-072).

## Pins

pin_order_ring_n.cfg puts every pin on the north edge (`#N` then `.*`); FP_PPL_MODE random_equidistant spreads them along it. The clk pin sorts first, so it sits at the north-west corner and the root clock net is 2,006.57 um long (longwire_s2b_2026-11-24). Moving clk above the CTS root buffer cut that net to 1,001.2 um but moved the mean flop clock arrival by about 0.01 ns at most, so it was not adopted (D-074).

## Why the ring

Narrowing the die on the 3 x 4 grid made each step worse: at 1,900 um hold failed by 0.0276 ns at max_ss on 2 AXI input paths and 40 SRAM dout1 pins were over max-cap; at 1,650 um placement failed (macros and halos took 84.7 % of the core). The ring with 40 um channels passed at 19 ns with setup +0.9236 ns and hold +0.1133 ns, and cleared the input hold that failed on the grid. With a 20 um halo, a 40 um channel had no standard-cell rows and the dout1 buffers ended up far from their pins; a 10 um halo took max-cap from 38 pins to 0 at all 9 corners and cut detailed-routing iterations from 11 to 6, at the cost of 52 antenna nets against 45. A post-route antenna ECO clears them (D-072).

A repeat run of the same configuration on the same machine gave byte-identical netlist, DEF and SPEF through step 57 and 288 of 289 identical final metrics, so the differences between floorplan runs come from their inputs (D-073), with one exception: the PDN step (step 20) can write a different DEF on the same inputs unless PYTHONHASHSEED is fixed (rebuild_compare_s2b_2026-11-28/README.md:21). A second rebuild inside the container image matched 284 of 289 metrics; the 5 that differ are all LVS counts from identical LVS inputs, and come from Netgen 1.5.278 in the image against 1.5.322 on the host (rebuild_compare_s2b_2026-11-28/README.md:19).

## Power grid and routing

met1 rails 0.48 um; met4 vertical and met5 horizontal straps, 3.0 um wide at a 40 um pitch, from custom_pdn_cfg.tcl; the SRAM power pins connect to VDD and VSS. Static IR drop is 1.99 mV worst on VDD and 2.00 mV on VSS with the 210 sources at the met5 strap ends on the left and right core edges at ff 1.95 V, 3.99 mV at 52.68 mW of a 30 mV static share (ir_em_s2b_210_2026-11-28, ir_budget_s2b_2026-11-19); the earlier 224-source model gave 3.52 mV. Worst EM, on the 210-source model, is via4 with one cut at 26.9 % of the tech LEF limit (pg_checks_s2b_2026-12-22).

GRT_LAYER_ADJUSTMENTS is 0.99 on li1 and 0.3 on met1 to met5, set in config_final_t1550.json; the PDK list is 0.99 then 0 on every metal, which had global routing assume full track capacity. GRT_ADJUSTMENT is not set; the per-layer list overrides it (DECISIONS.md LIM-04).

## Open

- The die of record is smaller than every die trial at 30 ns in analysis/qor/qor.csv (die_size_record_2026-11-20); at 19 ns three narrower dies on the 3 x 4 grid, 1,900, 1,750 and 1,650 x 2,060 um, were run and none passed (analysis/ledgers/ledger.csv:123-125, DEC-22).
- The run logs of p119_final_t1550_s2b contain no PDN-0110 warning (0 in 40 logs); every VDD and VSS shape is connected (D-072).
