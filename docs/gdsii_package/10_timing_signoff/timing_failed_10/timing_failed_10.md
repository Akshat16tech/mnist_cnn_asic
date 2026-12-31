# Timing signoff, failed 10: All 9 PDK corners analysed and repaired from run 8

Entry:    all 9 PDK corners analysed from run 8 (docs/DECISIONS.md), classed major failure
Date:     as in the record
Record:   docs/DECISIONS.md, entry LIM-23, quoted below (other entries named in [brackets])
Final:    timing_passed

## Result
Standalone STA on so_9cb842f_eco2 showed the premise wrong and found 949 max-slew violations at ss_100C_1v60 against the SDC's 0.75 ns limit that no step had repaired.

## Cause
Until run 7 the flow analysed and repaired only tt (STA_CORNERS min/nom/max tt, RSZ_CORNERS max/nom tt, violation gates *tt*), on the premise that the fast corner could not be evaluated without an SRAM ff Liberty.

## Change
From run 8: STA_CORNERS are the PDK's 9 (min/nom/max x tt_025C_1v80, ss_100C_1v60, ff_n40C_1v95), RSZ_CORNERS max_ss, max_tt, nom_tt, min_ff, and the setup and hold gates cover all corners. PnR set_max_fanout goes from 14 to 12 ([post-route antenna ECO]). Exit for run 8: 0 setup/hold violations and 0 max-slew violations at 0.75 ns at every corner, apart from the SRAM address pins' vendor 0.04 ns limit ([SRAM input timing arcs are extrapolated]).

## Full entry from the record

Until run 7 the flow analysed and repaired only tt (STA_CORNERS min/nom/max tt, RSZ_CORNERS max/nom tt, violation gates *tt*), on the premise that the fast corner could not be evaluated without an SRAM ff Liberty. Standalone STA on so_9cb842f_eco2 showed the premise wrong and found 949 max-slew violations at ss_100C_1v60 against the SDC's 0.75 ns limit that no step had repaired. From run 8: STA_CORNERS are the PDK's 9 (min/nom/max x tt_025C_1v80, ss_100C_1v60, ff_n40C_1v95), RSZ_CORNERS max_ss, max_tt, nom_tt, min_ff, and the setup and hold gates cover all corners. PnR set_max_fanout goes from 14 to 12 ([post-route antenna ECO]). Exit for run 8: 0 setup/hold violations and 0 max-slew violations at 0.75 ns at every corner, apart from the SRAM address pins' vendor 0.04 ns limit ([SRAM input timing arcs are extrapolated]).

## Files

tool.png   real console lines of the flow checkers on so_9cb842f_eco2: the slew check lists tt corners only
plot.svg   max-slew violations at the slow corner before (so_9cb842f_eco2, standalone STA) and after (run 8 so_3660582) all 9 corners were analysed
plot.png   same plot, 300 dpi

## Source

| file | taken from | sha256 |
|---|---|---|
| plot.svg | drawn from docs/DECISIONS.md: 949 (this entry), 10 / 2 / 2 (resizer slew margins entry) | 23d89cceaf2f4981 |
| so_9cb842f_eco2.console | console log so_9cb842f_eco2.console, lines 15708 to 15722 (box-drawing rule lines shortened) | 067117087c15c25d |
| tool.png | rendered from the lines above | 7172ed402a43bb2d |
| record entry text | repo at 3a3fd70: docs/DECISIONS.md | 182c321d3d1a4777 |
