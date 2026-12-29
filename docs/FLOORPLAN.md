# Floorplan

The floorplan of the layout of record, p119_final_t1550_s2b, from pnr/openlane/config_final_t1550.json. The 19 ns layout p63_19ns_eco used a different floorplan (a 3 x 4 macro grid on a 2,200 um die); its description is kept in docs/history/FLOORPLAN_19ns.md.

## Size

Die 2084.08 x 2058.56 um, core (30.36, 32.64) to (2053.44, 2026.40). Sizing is absolute: DIE_AREA and CORE_AREA set the size, so FP_CORE_UTIL has no effect. Standard cells take 295,468 um2 in s2b, 7.3 % of the 4,033,536 um2 core and 16.4 % of the core outside the 11 macros (final/metrics.json, pdn_summary_s2b_2026-11-21/pdn_census.log:1). The ring trial gave 16.3 % (D-072). Placement density target 40 %, tap-cell distance 13 um. At that density the cells need 738,670 um2 and the core has 1,797,530 um2 outside the macros, so the macros set the die size. Macros and cells together fill 62.8 % of the core.

| Axis | Macros, um | Gaps from core edge to core edge, um | Core, um | Margins, um | Die, um |
|---|---|---|---|---|---|
| x, bottom row | 4 x 455.30 = 1,821.20 | 40.02 + 40.12 + 40.12 + 41.50 + 40.12 = 201.88 | 2,023.08 | 30.36 + 30.64 | 2,084.08 |
| y, side columns | 4 x 446.46 = 1,785.84 | 43.33 + 37.70 + 43.14 + 34.98 + 48.77 = 207.92 | 1,993.76 | 32.64 + 32.16 | 2,058.56 |

## Macros

11 SRAM macros (sky130_sram_1kbyte_1rw1r_8x1024_8, 455.3 x 446.46 um) in a ring on the core edges, with the logic in the middle. Macro halo 10 um horizontal and 10.69 um vertical. Lower-left corners in um:

![The 11 SRAMs in the core with their port edges](figures/03_floorplan/01_fig_floorplan_s2b.png)

| Macro | Holds | x | y | Orientation | Read address and clk1 edge | dout1 edge | Write port edges |
|---|---|---|---|---|---|---|---|
| feature SRAM 0 | conv1, conv2 and fc1 output | 70.38 | 75.97 | N | east | north | west, south |
| feature SRAM 1 | conv1 and conv2 output | 70.38 | 560.13 | N | east | north | west, south |
| feature SRAM 2 | conv1 output | 70.38 | 1,049.73 | N | east | north | west, south |
| feature SRAM 3 | conv1 output | 70.38 | 1,531.17 | FS | east | south | west, north |
| feature SRAM 4 | conv1 output | 1,558.02 | 75.97 | FN | west | north | east, south |
| feature SRAM 5 | conv1 output | 1,558.02 | 560.13 | FN | west | north | east, south |
| feature SRAM 6 | pool1 and pool2 output | 1,558.02 | 1,049.73 | FN | west | north | east, south |
| feature SRAM 7 | pool1 output | 1,558.02 | 1,531.17 | S | west | south | east, north |
| image buffer | input pixels | 1,061.22 | 1,531.17 | FS | east | south | west, north |
| weight SRAM 0 | conv weights, then the fc stream | 565.80 | 95.01 | N | east | north | west, south |
| weight SRAM 1 | conv weights, then the fc stream | 1,061.22 | 95.01 | N | east | north | west, south |

Three of the ten read address bits come out on the dout1 edge. What each SRAM holds follows from the 1,024-byte decode in rtl/memory/feature_buffer.v:35-36.

Feature SRAMs 0 to 3 form the west column and 4 to 7 the east column. The image buffer sits in the top row and the two weight banks in the bottom row. scripts/floorplan/make_ring_variant.py writes these positions; the weight row and the image row are placed clear of the macro-halo strap lines (D-072).

## Channels

![Routing in the 34.98 um channel between feature SRAM 2 and 3](figures/07_routing/07_fig_channel_zoom_s2b.png)

| Gap | Width, um | Between the halos | SRAM pins facing it | Tracks along it | Tracks after the 0.3 adjustment |
|---|---|---|---|---|---|
| feature 0 to 1, and 4 to 5 | 37.70 | 6 rows | 23 | 55 met3 | 38 |
| feature 1 to 2, and 5 to 6 | 43.14 | 8 rows | 23 | 63 met3 | 44 |
| feature 2 to 3, and 6 to 7 | 34.98 | 5 rows | 22 | 51 met3 | 35 |
| feature 0 to weight 0 | 40.12 | 20.12 um | 19 | 87 met2, 43 met4 | 60, 30 |
| weight 0 to weight 1 | 40.12 | 20.12 um | 19 | 87 met2, 43 met4 | 60, 30 |
| weight 1 to feature 4 | 41.50 | 21.50 um | 18 | 90 met2, 45 met4 | 63, 31 |
| image buffer to feature 7 | 41.50 | 21.50 um | 18 | 90 met2, 45 met4 | 63, 31 |

Tracks are the gap over the pitch, rounded down, with nothing taken off for the power straps. Pins are from the SRAM LEF, without dout0, which is open. Routing does not set the width: 22 pins need 32 met3 tracks, 21.8 um. The cell rows between the halos do. A 20 um halo left no rows in a 40 um channel and 38 pins over max-cap; the 10 um halo leaves 5 to 8 rows and 0 pins (D-072). A 60 um channel was tried and had less setup slack, +0.2335 against +0.9236 ns (p87 runs in the table below).

## Pins

pin_order_ring_n.cfg puts every pin on the north edge (`#N` then `.*`); FP_PPL_MODE random_equidistant spreads them along it. The clk pin sorts first, so it sits at the north-west corner and the root clock net is 2,006.57 um long (longwire_s2b_2026-11-24). Moving clk above the CTS root buffer cut that net to 1,001.2 um but moved the mean flop clock arrival by about 0.01 ns at most, so it was not adopted (D-074).

| Group | Pins | x, um |
|---|---|---|
| clk | 1 | 21.39 |
| rst | 1 | 44.85 |
| read address: araddr, arready, arvalid | 6 | 68.31 to 185.61 |
| write address: awaddr, awready, awvalid | 6 | 209.07 to 326.37 |
| write response: bready, bresp, bvalid | 4 | 349.83 to 420.21 |
| read data: rdata | 32 | 443.67 to 1,170.93 |
| read response: rready, rresp, rvalid | 4 | 1,194.39 to 1,264.77 |
| write data: wdata | 32 | 1,288.23 to 2,015.49 |
| write handshake: wready, wvalid | 2 | 2,038.95 to 2,062.41 |

All 88 signal pins are on met2, 23.46 um apart. The order is the name sort that pin_order_ring_n.cfg gives; I did not plan it. 28 of the rdata bits and all rresp and bresp bits are constant outputs (WAIVERS.md W-TIEANT).

## Why the ring

Narrowing the die on the 3 x 4 grid made each step worse: at 1,900 um hold failed by 0.0276 ns at max_ss on 2 AXI input paths and 40 SRAM dout1 pins were over max-cap; at 1,650 um placement failed (macros and halos took 84.7 % of the core). The ring with 40 um channels passed at 19 ns with setup +0.9236 ns and hold +0.1133 ns, and cleared the input hold that failed on the grid. With a 20 um halo, a 40 um channel had no standard-cell rows and the dout1 buffers ended up far from their pins; a 10 um halo took max-cap from 38 pins to 0 at all 9 corners and cut detailed-routing iterations from 11 to 6, at the cost of 52 antenna nets against 45. A post-route antenna ECO clears them (D-072).

| Run | Clock, ns | Floorplan | Die, um | Setup, ns | Hold, ns | Pins over max-cap | Antenna nets | Result |
|---|---|---|---|---|---|---|---|---|
| p83_19ns_axireg | 19 | 3 x 4 grid | 2,200 x 2,200 | +1.8650 | +0.1068 | 0 | 31 | setup and hold met |
| p85b_19ns_die1900 | 19 | 3 x 4 grid | 1,900 x 2,060 | +1.1005 | -0.0276 | 40 | 50 | hold failed |
| p85b_19ns_die1750 | 19 | 3 x 4 grid | 1,750 x 2,060 | +0.2939 | -0.0525 | 39 | 67 | hold failed, 1 KLayout DRC error (ledger.csv:124) |
| p85b_19ns_die1650 | 19 | 3 x 4 grid | 1,650 x 2,060 | -15.5082 | -0.0207 | 49 | not routed | stopped at placement |
| p87_19ns_ring_c40 | 19 | ring, 40 um | 2,084.08 x 2,058.56 | +0.9236 | +0.1133 | 44 | 52 | setup and hold met |
| p87_19ns_ring_c60 | 19 | ring, 60 um | 2,144.34 x 2,132 | +0.2335 | +0.0851 | 0 | 30 | setup and hold met |
| p89_19ns_ring_c40 | 19 | ring, 40 um | 2,084.08 x 2,058.56 | +2.4419 | +0.0933 | 38 | 45 | setup and hold met |
| p89_19ns_ring_c40h10 | 19 | ring, 40 um, 10 um halo | 2,084.08 x 2,058.56 | +2.2199 | +0.1402 | 0 | 52 | setup and hold met |
| p119_final_t1550_s2b | 15.5 | ring, 40 um, 10 um halo | 2,084.08 x 2,058.56 | +0.7534 | +0.0643 | 0 | 0 | layout of record |

From analysis/ledgers/ledger.csv. Setup and hold are the worst over the corners each run timed: 9, or 3 for the 1,650 um run. The two 40 um rings at 19 ns, p87 and p89, have the same die and different slack, so compare each only with its own pair. Antenna nets are before the post-route ECO, except in the last row. Max-slew counts are left out (WAIVERS.md W-SLEW).

A repeat run of the same configuration on the same machine gave byte-identical netlist, DEF and SPEF through step 57 and 288 of 289 identical final metrics, so the differences between floorplan runs come from their inputs (D-073), with one exception: the PDN step (step 20) can write a different DEF on the same inputs unless PYTHONHASHSEED is fixed (rebuild_compare_s2b_2026-11-28/README.md:21). A second rebuild inside the container image matched 284 of 289 metrics; the 5 that differ are all LVS counts from identical LVS inputs, and come from Netgen 1.5.278 in the image against 1.5.322 on the host (rebuild_compare_s2b_2026-11-28/README.md:19).

## Power grid and routing

met1 rails 0.48 um; met4 vertical and met5 horizontal straps, 3.0 um wide at a 40 um pitch, set in config_final_t1550.json:46-49 and 145-146 and read by custom_pdn_cfg.tcl. The SRAM power pins form a met3 and met4 ring, and the grid reaches each SRAM through met5 straps (pd_details_s2b_2026-11-26). Static IR drop is 1.99 mV worst on VDD and 2.00 mV on VSS with 210 met5 sources (W-IR in WAIVERS.md) at ff 1.95 V, 3.99 mV at 52.68 mW of a 30 mV static share (ir_em_s2b_210_2026-11-28, ir_budget_s2b_2026-11-19); the earlier 224-source model gave 3.52 mV. Worst EM, on the 210-source model, is via4 with one cut at 26.9 % of the tech LEF limit (pg_checks_s2b_2026-12-22).

GRT_LAYER_ADJUSTMENTS is 0.99 on li1 and 0.3 on met1 to met5, set in config_final_t1550.json; the PDK list is 0.99 then 0 on every metal, which had global routing assume full track capacity. GRT_ADJUSTMENT is not set; the per-layer list overrides it (DECISIONS.md LIM-04).

## Open

- The die of record is smaller than every die trial at 30 ns in analysis/qor/qor.csv (die_size_record_2026-11-20); at 19 ns three narrower dies on the 3 x 4 grid, 1,900, 1,750 and 1,650 x 2,060 um, were run and none passed (analysis/ledgers/ledger.csv:123-125, DEC-22). No ring with a nominal channel below 40 um was run at 19 or 15.5 ns, so that limit is not known.
- The run logs of p119_final_t1550_s2b contain no PDN-0110 warning (0 in 40 logs). The ring first had 59 (cts_sram_leaves_2026-10-27/queue/p111_done.txt:2), and commit 548951b took it to 0 by placing the macros on cell rows. Every VDD and VSS shape is connected (D-072).
