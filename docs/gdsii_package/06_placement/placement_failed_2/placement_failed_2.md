# Placement, failed 2: tap cell density is a metric-reporting problem, not a routability one

Entry:    tap cell distance (docs/journal/DEBUG_JOURNAL.md), classed minor failure / method error
Date:     as in the record
Record:   docs/journal/DEBUG_JOURNAL.md, entry D-029, quoted below (other entries named in [brackets])
Final:    placement_passed

## Result
FP_TAPCELL_DIST in pnr/openlane/config.json is 7. The sky130A default is 13 (sky130A/libs.tech/openlane/config.tcl:79). 7 is 1.86x tighter: 14 um effective tap period against 26 um. sky130_fd_sc_hd__tapvpwrvgnd_1: CLASS CORE WELLTAP, SIZE 0.460 BY 2.720 = 1.2512 um^2.

## Cause
Because the cell has no signal pins, it contributes zero demand to the signal routing graph. Tap density is therefore refuted as a cause of the routing congestion.

## Change
It is kept in the floorplan sweep as configuration 2 for two reasons: it is a cheap control, and 64.7% of the instance count being tap cells distorts every per-instance metric reported by this project. No routability benefit is expected from changing it.

## Full entry from the record

FP_TAPCELL_DIST in pnr/openlane/config.json is 7. The sky130A default is 13
(sky130A/libs.tech/openlane/config.tcl:79). 7 is 1.86x tighter: 14 um effective
tap period against 26 um.

sky130_fd_sc_hd__tapvpwrvgnd_1: CLASS CORE WELLTAP, SIZE 0.460 BY 2.720
= 1.2512 um^2. Its only pins are VPWR and VGND.

63,928 tap cells against 34,902 non-tap standard cells: 64.7% of the instance
count, 79,986 um^2, 1.75% of core area.

Because the cell has no signal pins, it contributes zero demand to the signal
routing graph. Tap density is therefore refuted as a cause of the routing
congestion. It is kept in the floorplan sweep as configuration 2 for two
reasons: it is a cheap control, and 64.7% of the instance count being tap cells
distorts every per-instance metric reported by this project. No routability
benefit is expected from changing it.

Latch-up spacing requirement: UNKNOWN. Not asserted. The KLayout sign-off deck
contains 248 rules and none of them is a tap-spacing rule:
  grep -rin "latchup\|latch_up\|tap.*spacing" $PDK_ROOT/sky130A/libs.tech/klayout/
No spacing number is claimed anywhere in this project on the basis of 7 vs 13.

## Files

tool.png   real lines of the PDK of record: the default tap distance (13) and the tap cell LEF (no signal pins)
plot.svg   instance count of tap cells against all other cells, and the tap distance against the PDK default
plot.png   same plot, 300 dpi

## Source

| file | taken from | sha256 |
|---|---|---|
| plot.svg | drawn from the record entry text (repo a1b6486), values: 63,928 / 34,902 instances; FP_TAPCELL_DIST 7 / 13 | 73bf036573f48ecc |
| config.tcl | open_pdks 0fe599b2: sky130A/libs.tech/openlane/config.tcl, lines 77 to 81 | not recorded |
| sky130_fd_sc_hd.lef | open_pdks 0fe599b2: sky130A/libs.ref/sky130_fd_sc_hd/lef/sky130_fd_sc_hd.lef, lines 54637 to 54648 | 3a3ea4e9d0973402 |
| record entry text | repo at 3a3fd70: docs/journal/DEBUG_JOURNAL.md | bbd1d4ce2b41395d |
