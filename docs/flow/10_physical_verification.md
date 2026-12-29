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

Magic also prints messages about unknown layers while it reads that SRAM: 18 lines, on 5 mask and boundary layers in 4 bitcells, which its tech file does not map. scripts/checks/magic_log_check.py passes these lines by name and stops a run on any other Magic error line (LIM-11 in [DECISIONS.md](../DECISIONS.md)).

The checks can fail. One met1 rectangle planted in the top cell gives 24 Magic errors, all at that spot ([magic_drc_gds_s2b_2026-11-17](../evidence/magic_drc_gds_s2b_2026-11-17)).

The KLayout deck of the flow was tried on a test GDS with two met2 squares 0.10 um apart, where the rule asks for 0.14 um. It gives one item, m2.2 ([make_pv_faults_2026-12-28](../evidence/make_pv_faults_2026-12-28)). Magic reports the same gap ([drc_met2_canary_2026-12-27](../evidence/drc_met2_canary_2026-12-27)).

Two more rules of Magic were tried on test cells. A tap 18 um from its diffusion is reported by LU.2 and LU.3, and one at 14 um is not. A met1 wire of 1,000 um on one gate is reported by the antenna check of Magic, and one of 100 um is not ([drc_test_cells_2026-12-28](../evidence/drc_test_cells_2026-12-28)).

`make pv` repeats the GDS hash, the flow's six DRC, antenna and LVS counts, the KLayout DRC and the Magic DRC, and stops at the first one that fails. On this layout all four pass ([make_pv_s2b_2026-12-28](../evidence/make_pv_s2b_2026-12-28)). LVS and antenna are read from the flow run and are not repeated by it.

## LVS

The flow's own LVS compares cells and their connections. A second run extracted the transistors of the standard cells from the GDS: 24,468 devices and 24,320 nets, and the circuits match. An open net planted in a copy is found ([lvs_transistor_s2b_2026-11-20](../evidence/lvs_transistor_s2b_2026-11-20)).

Five faults were planted in copies of the extracted netlist: an open and a short on the netlist of the flow, and a short, a wrong rail and an open supply on the one from the GDS. Netgen reports each of them and matches the two unchanged netlists ([lvs_canary_s2b_2026-12-28](../evidence/lvs_canary_s2b_2026-12-28)). All five sit at one hold cell, outside the SRAMs.

The two runs count differently. The flow has 24,471 devices, three more. Its Netgen step merges all copies of three cell types, two fill cells and the tap, into one device each, and the second run drops those types from the count. The other 247 classes agree.

SRAMs, tie cells and diodes are compared by their pins. Inside the SRAMs nothing is compared, so an open or a short in a macro would not show. That is W-LVS-SRAM, and it closes with an LVS that reads the macro's own netlist ([lvs_scope_s2b_2026-11-19](../evidence/lvs_scope_s2b_2026-11-19)).

The netlist ERC finds no net without a driver, and it reports one that was planted in memory ([erc_netlist_s2b_2026-11-19](../evidence/erc_netlist_s2b_2026-11-19)). It covers nets and not wells. For the wells there are the distance of each cell to its tap ([tap_reach_s2b_2026-11-19](../evidence/tap_reach_s2b_2026-11-19)) and the latch-up rules in the Magic DRC.

## Antenna

OpenROAD finds no antenna violation on the final layout, with a gate area on all 34 SRAM input pins. The vendor LEF has no gate areas, and the check skips a net without one: on the layout before the ECO it reports 32 nets as read and 36 with the areas added ([sram_gate_canary_2026-12-28](../evidence/sram_gate_canary_2026-12-28)).

## One layout, built again

The ECO and the signoff steps were replayed a month later from the same inputs. The new GDS has another hash, 35b18c9f4de54cb4, and a comparison of the two layouts finds 0 differing shapes on 52 layers. The bytes differ in the dates and in a prefix that Magic puts on the SRAM cell names ([gds_xor_replay_s2b_2026-12-25](../evidence/gds_xor_replay_s2b_2026-12-25), [rebuild_compare_s2b_2026-11-28](../evidence/rebuild_compare_s2b_2026-11-28)). The same comparison between this layout and the one before the ECO gives 1,672,855 items, so it does report differences where there are some ([xor_t1550_s2b_2026-11-19](../evidence/xor_t1550_s2b_2026-11-19)).

Two rebuilds in November reached the database of the record byte for byte. With the host tools 288 of 289 metrics are equal; the one that differs is the average VSS drop at nom_tt ([rebuild_compare_s2b_2026-11-18](../evidence/rebuild_compare_s2b_2026-11-18)). A rebuild in the container image has 284 equal, and the other 5 are LVS counts from its older Netgen ([rebuild_compare_s2b_2026-11-28](../evidence/rebuild_compare_s2b_2026-11-28)).

The hash therefore names one file, and the record is that file. The GDS is too large for git. It is in the release archive, whose hash is in [RESULTS.md](../RESULTS.md#archives).

## Gates that stop a wrong run

Each gate was given one or two wrong inputs and one clean input. All 16 cases came out as expected ([gate_tests_2026-12-28](../evidence/gate_tests_2026-12-28)). The tool versions they compare with are in [TOOLS.md](../TOOLS.md).

| Gate | Wrong input it stops |
|---|---|
| scripts/run_flow.sh | overwriting a run, a run tag in use |
| scripts/env_check.sh | another OpenROAD version |
| scripts/run_flow_checked.sh | the same, before a flow run starts |
| scripts/checks/flow_guard.py | a planted key in the flow configuration |
| scripts/checks/magic_log_check.py | a planted line in a Magic log, a run without a Magic log |
| scripts/checks/lint/run_lint.sh | a planted unused wire in the RTL |
| scripts/checks/check_manifests.sh | a changed evidence file |

Long runs start through scripts/run/run_guarded.sh, which can stop a run at a set time or output size. It sets no memory limit. The Magic DRC of the GDS had one from prlimit, 4.5 GiB, and peaked at 1,212,004 kB ([magic_drc_gds_s2b_2026-11-17](../evidence/magic_drc_gds_s2b_2026-11-17)).

## Warnings the tools printed

No step printed a numbered error. The numbered warnings, counted in the logs of the step folders (not in git):

| Code | Parent run | After the ECO | What it says |
|---|---|---|---|
| STA-0450 | 33 | 3 | the virtual clock vclk_host has no network to propagate through |
| STA-1140 | 31 | 3 | a timing library was read a second time |
| ORD-0039 | 19 | 13 | the start file .openroad is not read with -python |
| ODB-0220 | 11 | 9 | the technology LEF has a statement that is obsolete |
| DRT-0349 | 10 | 0 | the router skips one form of the enclosure rule on mcon; the DRC runs above check the finished layout |
| GRT-0097 | 3 | 0 | no global routing found for nets |
| RSZ-0065 | 2 | 0 | a wire length limit under 4,100 um adds delay; it is set to 1,000 um |

## Not done

- Minimum metal density was not checked, because the block has no fill. Fill belongs to the parent chip and changes the parasitics. The maximum density check gives 0 items ([density_s2b_2026-11-19](../evidence/density_s2b_2026-11-19), W-DENSITY).
- No foundry precheck was run. This version is a block without pads or a seal ring and is not a tape-out (DEC-15 in [DECISIONS.md](../DECISIONS.md)).
