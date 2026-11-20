# antenna_eco_run7_2026-09-28

This folder had no README. The lines below are what the repo already records about it.

## Where the docs cite it

- docs/DEBUG_JOURNAL.md line 1995: Symptom: run so_9cb842f ended with 47 antenna nets. The flow repairs antennas at global routing, and detailed routing then changes the wires; OpenLane 2.3.10 has no post-route antenna step. A post-route ECO in OpenROAD (
- docs/DECISIONS.md line 945: Run so_9cb842f ended with 47 antenna nets after the flow's global-route-stage repair (margin 25, 5 iterations): detailed routing changes the wires after that repair. OpenLane 2.3.10 has no post-route antenna step, so a p

## Files

- eco_antenna.tcl (1268 bytes)
- eco_fanout_split_attempt.tcl (3813 bytes)
- eco_global_connect.tcl (864 bytes)
- summary.txt (3448 bytes)
