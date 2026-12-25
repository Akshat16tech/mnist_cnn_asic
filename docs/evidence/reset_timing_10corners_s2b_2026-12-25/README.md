# Reset recovery, removal, release and tree at 10 corners, s2b

OpenSTA on the final database at the 9 signoff corners and at max_ss_n40C_1v60, with the rst false path left out of the signoff SDC. The 10 values that were on record come back unchanged (GATE, RST and REL lines of summary.txt).

- Release from the second synchroniser flop meets setup and hold at all 10 corners: worst setup +1.0416 ns (max_ss_n40C_1v60), worst hold +0.2651 ns (min_ff_n40C_1v95).
- Between the two flops: worst setup +12.5305 ns, worst hold +0.3041 ns, same corners.
- Removal at SET_B is -3.6693 to -1.1417 ns and recovery +10.0417 to +12.2744 ns. rst is asynchronous, so these only place the release against the edge (W-RSTSYNC in docs/WAIVERS.md).

The reset tree has 239 nets in 12 levels, at most 10 gate loads per net, and 1,756 logic inputs. pd_details_s2b_2026-11-26 gives 1,775 and 15 because it counts 27 antenna diodes as loads and stops at 2 delay cells. Worst slew at a logic input is 0.4412 ns at max_ss_100C_1v60 and 0.5748 ns at max_ss_n40C_1v60.
