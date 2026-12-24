# DRC record of s2b

Layout p119_final_t1550_s2b, GDS sha256 1fcb24d6a591cd39 (the Magic stream-out, byte-identical to final/gds). One row per check, then the deck facts behind the rows.

| Check | Tool or deck | Result | Evidence |
|---|---|---|---|
| Detailed-route DRC, ECO route of s2b | OpenROAD detailed router | 0 after iterations 0 to 6 (14,618, 6,543, 6,232, 725, 85, 12, 0); the first antenna repair pass gives 1,640, 282, 249, 0 and the second 45, 13, 6, 0 | eco_chain_s2b_2026-11-17/eco.log |
| Detailed-route DRC, parent route (p119_final_t1550 step 45) | OpenROAD detailed router | 0 after 6 iterations (13,052, 5,880, 5,225, 494, 42, 0); the s2b final/metrics.json repeats these values | final/metrics.json of p119_final_t1550 |
| KLayout DRC in the flow (step 19) | sky130A_mr.drc | 0 | final/metrics.json |
| KLayout sky130A.lydrc, SRAMs included, front-end rules off (deck default) | sky130A.lydrc | 79,522 items in 28 rule and cell pairs, all inside OpenRAM cells | drc_klayout_full_s2b_2026-11-19 |
| KLayout mr deck with the SRAM exclusion off | sky130A_mr.drc, sram_exclude=false | 21 items in 8 rule and cell pairs, implant rules in the OpenRAM periphery | drc_mr_sram_noexclude_s2b_2026-11-19 |
| Floating metal | sky130A_mr.drc, floating_met=true | 1 item, m2.x, explained in its note | floating_metal_drc_s2b_2026-11-19 |
| Zero-area shapes; pin and label purposes | zeroarea.rb.drc; pin_label_purposes_overlapping_drawing.rb.drc | 0; 0 | drc_zeroarea_pinlabel_s2b_2026-11-19 |
| Magic DRC from the DEF, SRAMs as LEF | Magic 8.3.489 | COUNT 0 in two runs | magic_drc_hybrid_s2b_2026-11-17 |
| Magic DRC from the GDS, SRAMs as LEF abstracts | Magic 8.3.489 | COUNT 0; a met1 rectangle planted in the top cell gives COUNT 24 | magic_drc_gds_s2b_2026-11-17 |
| Magic illegal overlap | flow | 0 | final/metrics.json |
| XOR, Magic against KLayout stream-out | flow | 0 | final/metrics.json |
| Maximum density | KLayout | 0 items; metal density 3.69 % (met3) to 26.31 % (li1) | density_s2b_2026-11-19 |
| Minimum density | not run | the block has no fill | density_s2b_2026-11-19 |
| Antenna | OpenROAD | 0 nets, 0 pins | final/metrics.json |

The s2b run has no Magic DRC step; the two Magic rows are separate runs on the same layout.

## Deck facts

SRAM exclusion. sky130A_mr.drc sets SRAM_EXCLUDE to true by default (line 49). When it is on, the deck drops cells matching *sky130_sram_*kbyte_* from the nsdm, psdm and nwell checks (lines 259 to 262). With it off, the 21 items above appear, all in the OpenRAM periphery.

Floating metal. The deck reads the switch as $floating_met (line 76). The flow passes floating_metal, which the deck does not read, so the check stays off whatever that option is set to.

nsd and nsdm. Both KLayout decks call GDS layer 93/44 nsdm (sky130A.lydrc line 102, sky130A_mr.drc line 130). Magic's tech file writes the same GDS layer under the name NSDM (sky130A.tech line 3874). Magic also has a layer named nsd (line 441), defined there as ndiff_in_nwell.

## Diode count

antenna_diodes_count in final/metrics.json is 443. 42-openroad-repairantennas of p119_final_t1550 wrote it, and no later step updates it, including all 20 steps of the s2b signoff run. The layout has more diodes: 490 diode_2 cells in the DEF that step 42 itself writes (its 1-diodeinsertion substep), and in every later DEF of p119_final_t1550, and 615 in the final DEF of s2b, all named ANTENNA. 615 is the count of record. By name these 615 diode_2 cells of the final DEF (be593eb9) are 568 ANTENNA_# with a number only, 44 on hold cells, 2 on input buffers and 1 on a clock buffer. diode_counts.txt has the counts and the commands.
