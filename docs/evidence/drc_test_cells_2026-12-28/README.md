# Latch-up and antenna rules of Magic on test cells

Magic 8.3.489 with the sky130A tech file reports a tap that is too far away and a wire that is too long for its gate, and passes the shorter cases.

| Cell | Case | Result |
|---|---|---|
| n and p diffusion with a contacted tap | tap 10 um away | LU.2 and LU.3 clean |
| the same | tap 14 um away | LU.2 and LU.3 clean |
| the same | tap 18 um away | LU.2 and LU.3 reported; the rules allow 15 um |
| one gate of 0.2 um2 with a met1 wire | 5 um long | antenna clean |
| the same | 100 um long | antenna clean |
| the same | 1,000 um long | reported, ratio 3,605.91 against a limit of 400 |

The tap cells also give enclosure errors at their contacts (licon.7, li.5), which are drawn without margin and are not the subject. The antenna test is the antennacheck command of Magic. The signoff antenna check of the layout is the one of OpenROAD (sram_gate_canary_2026-12-28).

lu.tcl and ant.tcl draw the cells. The distance comes from TAP_UM and the length from MET_UM.
