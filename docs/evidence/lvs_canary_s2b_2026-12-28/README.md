# LVS canary on the s2b layout

Netgen matches the two unchanged netlists of the layout of record and reports each of the five planted faults.

| Run | Netgen | Fault |
|---|---|---|
| flow_control | match | as extracted |
| flow_open | mismatch reported | Xhold340 pin 1: u_conv.wbank_1\[13\]\[7\] is now canary_open, 1 lines changed |
| flow_short | mismatch reported | net u_conv.wbank_1\[13\]\[7\] joined to net3571, 3 lines changed |
| gds_control | match | as extracted |
| gds_short | mismatch reported | net net3571 joined to u_conv.wbank_1\[13\]\[7\], 2 lines changed |
| gds_wrong_rail | mismatch reported | Xhold340 pin 6: VDD is now VSS, 1 lines changed |
| gds_supply_open | mismatch reported | Xhold340 pin 6: VDD is now canary_vdd_open, 1 lines changed |

The flow_ runs use the netlist extracted from the layout database in the flow, the gds_ runs the one extracted from the GDS (lvs_flow_s2b_2026-12-24). A fault is one edit of a hold cell or its input net in a copy of the extracted netlist.

These faults sit on standard cells. The inside of the SRAM macros is outside this LVS (docs/WAIVERS.md).

Files: results.txt with net counts and run times, plant.py makes the faults, *.log.gz are the Netgen logs, inputs.sha256 the two netlists and the settings file.
