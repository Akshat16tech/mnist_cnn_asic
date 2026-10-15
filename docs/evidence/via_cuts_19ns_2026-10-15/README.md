# Via cut counts of the signed-off DEF (p63_19ns_eco), 2026-10-15

Inputs: final DEF of p63_19ns_eco (sha16 417bf6d73f46efb8) and the sky130_fd_sc_hd tech LEF sky130_fd_sc_hd__nom.tlef (sha16 5de46c6f7c2cf825), open_pdks 0fe599b2.

via_cuts.py counts every via instance in NETS (signal routing) and SPECIALNETS (power grid). Cuts per via come from the tech LEF for fixed vias (rectangles on the cut layer) and from the DEF VIAS section for generated vias (ROWCOL; the DEF leaves ROWCOL out for 1 x 1 vias, which are counted as one cut). Every token after a coordinate that is not a known via is counted: 0. A plain word count of each via name per section agrees with the parsed count. Output: via_cuts_output.txt, via_counts.tsv.

## Signal nets

186,326 via instances, all single-cut: M1M2_PR 95,701, L1M1_PR_MR (mcon) 83,637, M2M3_PR 5,813, M3M4_PR 1,148, M1M2_PR_MR 27. No redundant-via insertion ran in this flow.

## Power grid

| cut layer | via | cuts per via | instances |
|---|---|---|---|
| via (met1-met2) | via2_3_3000_480_1_9_320_320 | 9 | 18,081 |
| via2 (met2-met3) | via3_4_3000_480_1_7_400_400 | 7 | 18,081 |
| via3 (met3-met4) | via4_5_3000_480_1_7_400_400 | 7 | 18,081 |
| via4 (met4-met5) | via5_6_*_1_1_1600_1600 (4 sizes) | 1 | 3,210 |

OpenROAD names generated vias by layer index counted from li1, so via4_5 is the met3-met4 via (cut layer via3); the cut layer above comes from each via's LAYERS field, not from its name.

## Effect on the IR and EM record

docs/evidence/ir_em_19ns_2026-10-08 gives via EM "one cut assumed". For via4 that is the real geometry: every power-grid via4 is single-cut, so 23.74 % of the limit stands as measured. For via, via2 and via3 the grid uses arrays of 9, 7 and 7 cuts. PDNSim does not state whether its via current is per cut or per array, so the 12.62 % and 7.62 % figures there are left as they are and not divided here.
