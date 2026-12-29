# Static IR drop and power-grid EM at 19 ns (2026-10-08)

Database: the signed-off 19 ns layout p63_19ns_eco (docs/evidence/eco_19ns_2026-10-08). Method: the committed Pack C
scripts (scripts/signoff/pack_c: ir_em.tcl, vsrc_edge.py, ir_report.py), the same as docs/evidence/ir_em_eco2_2026-09-30.
PDNSim analyze_power_grid on final/odb with the max SPEF, sky130_fd_sc_hd ff_n40C_1v95 cells plus the SRAM TT library,
the final SDC, propagated clocks, VDD at 1.95 V. Budget: 90 mV (5 % of 1.8 V).

Two source models bound the drop: STRAPS (sources on the met5 straps, strap_track_pitch 12) and edge-fed (106 sources per
net at the ends of the 53 met5 straps, from the DEF power pins). Two activity sets: the default (vectorless, as on
2026-09-30) and the conv1 VCD window from the 5.3 gate-level simulation (207,164 pins annotated). ir_em_act.tcl is
ir_em.tcl with read_vcd (conv1 only) and report_power added after set_propagated_clock.

| sources | activity | total power at ff 1.95 V | worst VDD | worst VSS | % of 90 mV | 2026-09-30 worst (30 ns, old RTL) |
|---|---|---|---|---|---|---|
| STRAPS | default | 36.621 mW | 0.235 mV | 0.236 mV | 0.26 | 0.150 mV |
| STRAPS | conv1 | 35.370 mW | 0.235 mV | 0.236 mV | 0.26 | |
| edge-fed | default | 36.621 mW | 1.32 mV | 1.34 mV | 1.49 | 0.773 / 0.767 mV |
| edge-fed | conv1 | 35.370 mW | 1.25 mV | 1.25 mV | 1.39 | |

Decision (2026-10-08): 5.4 closed on margin. Worst static drop 1.34 mV (edge-fed, VSS, default activity), 98.5 % of the
budget left. No strap-pitch sweep: it would only measure margin that is not needed at 19 ns.

## EM (default activity, the higher-current case; conv1 is lower on every layer)

Worst segment current per layer against the tech LEF DCCURRENTDENSITY AVERAGE (sky130_fd_sc_hd__nom.tlef), narrowest PDN
wire per layer (default/ir_report.out).

| layer | worst current | limit | usage |
|---|---|---|---|
| met4 wire (3.0 um) | 0.6705 mA | 20.4 mA | 3.29 % |
| met1 rail (0.48 um) | 0.0366 mA | 1.344 mA | 2.72 % |
| met5 wire (3.0 um) | 0.6453 mA | 30.51 mA | 2.12 % |
| via4, one cut assumed | 0.5912 mA | 2.49 mA | 23.74 % |
| via (met1-met2), one cut assumed | 0.0366 mA | 0.29 mA | 12.62 % |
| via2 and via3, one cut assumed | 0.0366 mA | 0.48 mA | 7.62 % |

PDNSim does not report the cut count of a via segment. Even with one cut everywhere every via is under 24 % of its limit,
so the cut count cannot change the verdict.

## Reading

- Edge-fed drop rose from 0.767 to 1.34 mV (x1.75) while ff power rose from 22.813 to 36.621 mW (x1.61). Scaling the old
  result by power predicts 1.23 mV; the rest comes from the worst node moving. It is now at (796.26, 1112.48) um
  (clkbuf_5_21__f_clk, default) and on u_img_buf.u_sram (835.77, 835.23) um with conv1, not near the die centre as on
  2026-09-30. Why it moved was not analysed (maps in default/ and conv1/).
- The STRAPS worst node sits on SRAM supply pins in both activity sets. SRAM power does not depend on activity (5.3), so
  that number does not change with the VCD.
- Default activity gives 3.4 % more power than the conv1 window, so the default runs are the upper bound here.
- Added 30 Dec 2026: the titles of the four maps in conv1/ say vectorless. The activity of those runs is the conv1 VCD.

## Limits

- Static drop only. The 11 SRAM macros switch on the same clock edge; peak current and dynamic droop are not analysed
  (PDNSim is static).
- Power-grid EM only; signal and clock net EM not analysed. The LEF limits are DC average values.
- The SRAM library is TT only (1.8 V), so the macro current at 1.95 V comes from the TT tables (LIM-01).
- Voltage and EM segment CSVs are not committed (size); csv_sha256.txt and csv_sizes.txt identify them in ~/scratch/s1446.
