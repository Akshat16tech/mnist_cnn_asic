# Static IR drop of s2b against the earlier layouts

Every number below is copied from a committed evidence folder; nothing was rerun. All runs are static PDNSim at ff 1.95 V with default activity, worst node per net.

| layout | clock | edge VDD mV | edge VSS mV | straps VDD mV | straps VSS mV | evidence |
|---|---|---|---|---|---|---|
| so_ef854d9_eco2 | 30 ns | 0.773 | 0.767 | 0.150 | | ir_em_eco2_2026-09-30 |
| p63_19ns_eco | 19 ns | 1.32 | 1.338 | 0.235 | 0.236 | ir_em_19ns_2026-10-08, ir_worst_node_correction_2026-10-13 |
| p87_19ns_ring_c40 | 19 ns | 1.41 | | 0.339 | | ir_p90_2026-10-26 |
| p90_19ns_ring_c40h10_ant | 19 ns | 1.62 | 1.39 | 0.345 | 0.271 | ir_p90_2026-10-26 |
| p119_final_t1550_s2b | 15.5 ns | 1.79 | 1.73 | 0.284 | 0.320 | ir_em_s2b_2026-10-30, ir_budget_s2b_2026-11-19 |

Blank cells are not in the repo. For so_ef854d9_eco2 one strap value is recorded (0.150 mV, the worse net). For p87_19ns_ring_c40 the ir_p90 README gives the edge value and the VDD strap value only.

Edge sources: 106 per net on p63_19ns_eco, 106 VDD and 110 VSS on p90_19ns_ring_c40h10_ant, 114 VDD and 110 VSS on s2b. The edge model gives the larger drop on every layout, so it is the one compared.

s2b has the largest edge drop of the five: 1.79 mV on VDD, 1.99 % of 90 mV (5 % of 1.8 V), and 1.73 mV on VSS, 1.92 %. Against p90_19ns_ring_c40h10_ant, the ring floorplan at 19 ns, edge VDD is 0.17 mV higher (x1.105) and edge VSS 0.34 mV higher. Against p63_19ns_eco, the grid floorplan at 19 ns, edge VDD is x1.356. The s2b strap values are below p90 on VDD and above it on VSS.

The project budget for static drop in ir_budget_s2b_2026-11-19 is 30 mV; s2b uses 3.52 mV of it (VDD drop plus VSS bounce), 11.7 %.

Note (2026-11-28): the s2b values above come from the 224-source model of ir_em_s2b_2026-10-30. With its 14 sources at met5 strap breaks inside the core left out (ir_em_s2b_210_2026-11-28), s2b gives 1.989 mV on VDD in all 3 runs and 1.983 to 2.001 mV on VSS over 3 runs, 3.99 mV of the 30 mV share at the worst.

Not separated: how much of each change comes from the floorplan, the clock period and the switching power. The power at ff 1.95 V is recorded only for p63_19ns_eco (36.621 mW) and so_ef854d9_eco2 (22.813 mW) in these folders.
