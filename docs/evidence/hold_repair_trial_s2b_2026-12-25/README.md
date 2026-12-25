# Can repair_timing fix hold on the finished layout

OpenROAD ad808fd on a copy of the final database at max_ff, the corner of the worst hold of record (+0.0643 ns). The layout of record is unchanged.

- Run A, repair_timing -hold: no hold violation found, nothing inserted.
- Run B, with a hold margin of 0.0693 ns, 0.005 ns above the worst slack: 1 endpoint, 2 hold buffers inserted. After it 2 nets have no wires and check_placement fails on 2 cells (DPL-0033).

A hold fix on the finished layout therefore needs placement and routing of the new cells, and signoff again. The +0.0784 ns that run B reports does not count, since 2 nets are unrouted. In both runs the tool warns that it uses wire load models (RSZ-0021).

A second trial adds detailed_placement: hold_repair_placed_s2b_2026-12-25.
