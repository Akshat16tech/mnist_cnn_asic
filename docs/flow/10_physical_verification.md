# Physical verification

The final GDS, 1fcb24d6a591cd39, passes route DRC, the KLayout DRC of the flow, Magic DRC, XOR and antenna with 0 each, and its transistors match the netlist ([drc_record_s2b_2026-11-20](../evidence/drc_record_s2b_2026-11-20), [lvs_transistor_s2b_2026-11-20](../evidence/lvs_transistor_s2b_2026-11-20)). Behind each 0 stands a deck with a scope, and the scope ends at the SRAMs.

![The full layout with the 11 SRAMs and the pins on the north edge](../figures/10_physical_verification/01_img_gds_labelled_s2b.png)

## What a DRC result of 0 covers

| Run | SRAMs | Items |
|---|---|---|
| KLayout, the deck of the flow | left out of the implant checks | 0 |
| the same deck with the SRAMs in | included | 21, all implant rules in the SRAM periphery |
| KLayout, the full back-end deck | included | 79,522, all in OpenRAM cells |
| Magic, on the GDS | read as outlines | 0 |

The vendor's SRAM was therefore checked alone with the full back-end deck. It gives the same 28 rows with the same counts, so none of the items comes from this layout ([drc_sram_alone_s2b_2026-12-19](../evidence/drc_sram_alone_s2b_2026-12-19), [drc_klayout_full_s2b_2026-11-19](../evidence/drc_klayout_full_s2b_2026-11-19)). Most of them, 68,650, are one rule on how far met1 reaches over its contacts. The macro is used as the PDK delivers it. A foundry has to accept those items or the next revision needs another SRAM, which is W-DRC-SRAM in [WAIVERS.md](../WAIVERS.md).

The checks can fail. One met1 rectangle planted in the top cell gives 24 Magic errors, all at that spot ([magic_drc_gds_s2b_2026-11-17](../evidence/magic_drc_gds_s2b_2026-11-17)).

## LVS

The flow's own LVS compares cells and their connections. A second run extracted the transistors of the standard cells from the GDS: 24,468 devices and 24,320 nets, and the circuits match. An open net planted in a copy is found ([lvs_transistor_s2b_2026-11-20](../evidence/lvs_transistor_s2b_2026-11-20)).

The two runs count differently. The flow has 24,471 devices, three more. Its Netgen step merges all copies of three cell types, two fill cells and the tap, into one device each, and the second run drops those types from the count. The other 247 classes agree.

SRAMs, tie cells and diodes are compared by their pins. Inside the SRAMs nothing is compared, so an open or a short in a macro would not show. That is W-LVS-SRAM, and it closes with an LVS that reads the macro's own netlist ([lvs_scope_s2b_2026-11-19](../evidence/lvs_scope_s2b_2026-11-19)).

## One layout, built again

The ECO and the signoff steps were replayed a month later from the same inputs. The new GDS has another hash, 35b18c9f4de54cb4, and a comparison of the two layouts finds 0 differing shapes on 52 layers. The bytes differ in the dates and in a prefix that Magic puts on the SRAM cell names ([gds_xor_replay_s2b_2026-12-25](../evidence/gds_xor_replay_s2b_2026-12-25), [rebuild_compare_s2b_2026-11-28](../evidence/rebuild_compare_s2b_2026-11-28)). The same comparison between this layout and the one before the ECO gives 1,672,855 items, so it does report differences where there are some ([xor_t1550_s2b_2026-11-19](../evidence/xor_t1550_s2b_2026-11-19)).

The hash therefore names one file, and the record is that file. The GDS is too large for git. It is in the release archive, whose hash is in [RECORD.md](../RECORD.md).

## Not done

- Minimum metal density was not checked, because the block has no fill. Fill belongs to the parent chip and changes the parasitics. The maximum density check gives 0 items ([density_s2b_2026-11-19](../evidence/density_s2b_2026-11-19), W-DENSITY).
- No foundry precheck was run. This version is a block without pads or a seal ring and is not a tape-out (DEC-15 in [DECISIONS.md](../DECISIONS.md)).
