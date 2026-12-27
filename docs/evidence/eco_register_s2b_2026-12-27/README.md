# Register of the post-route ECO rounds, s2b

Six rounds led to the layout of record. Each one starts from the same database, step 43 of p119_final_t1550 (766918bb6af7921f), repeats the lists of the rounds before it and adds its own. The last one, s2b, brings all 220 SRAM address pins under the 0.077 ns target and was adopted.

| Round | Date | Edits | Output ODB | Antenna nets, first route to end | Diodes | Setup, max_ss | Hold, max_ff | Left over | Decision |
|---|---|---|---|---|---|---|---|---|---|
| before the ECO | 2026-10-28 | none | 766918bb6af7921f | - | - | +0.8120 | +0.0617 | 193 address pins over 0.077 ns, worst 0.3425 | input of every round |
| pass 1 | 2026-10-28 | 17 buffers | 787fa867858249f7 | 53 to 0 | 639 | not kept | not kept | 3 SRAM clock pins on nets with added diodes | replaced by pass 2 |
| pass 2 | 2026-10-28 | 20 buffers | 76913d3dbcb5bdcc | 49 to 0 | 619 | +0.6901 | +0.0610 | 15 other pins over 0.75 ns | replaced by pass 3 |
| pass 3 | 2026-10-28 | 49 buffers, 10 driver swaps | 6e427c01bf729a6f | 53 to 0 | 609 | +0.7261 | +0.0694 | 1 other pin over 0.75 ns | replaced by pass 4 |
| pass 4 | 2026-10-29 | 73 buffers, 22 driver swaps | 08ea28963786d2c2 | 54 to 0 | 605 | +0.6406 | +0.0587 | 201 address pins over 0.077 ns, worst 0.3837 | kept as the base for the address pins |
| s1 | 2026-10-29 | pass 4 and 193 address driver swaps | a79957df9a681881 | 53 to 0 | 614 | not kept | not kept | 83 address pins over 0.077 ns, worst 0.1422 | replaced by s2b |
| s2b | 2026-10-29 | s1 and 121 address pin buffers | 57594d684d7097bd | 47 to 0 | 615 | +0.7534 | +0.0643 | 0 address pins over 0.077 ns, worst 0.0689 | adopted |

Slacks are in ns, from the signoff STA of the flow with the typical SRAM library. Every round ended with 0 routing violations. For pass 1 and s1 no slack is on record, because their run folders are no longer in pnr/openlane/runs.

Against its input, s2b costs 0.0586 ns of setup at max_ss and gains 0.0026 ns of hold at max_ff. Hold fell at 8 of the 9 corners (eco_before_after_s2b_2026-12-23). All 220 address pins stay over the 0.04 ns of the vendor table at the SS corners (W-SLEW in docs/WAIVERS.md).

## Earlier trials

Eleven antenna ECOs ran on earlier databases. None is part of the layout of record.

| Folder | Input ODB | Output ODB | Antenna nets after the first route | Repair loops | Diodes | Antenna nets left |
|---|---|---|---|---|---|---|
| eco_ant_c40h10_2026-10-25 | 2e8d1c1bad697338 | 74e9eba663e63ab7 | 52 | 3 | 680 | 0 |
| eco_ant_cd50_2026-10-26 | 70cb7ec38b765fed | e3f684c13e76f0d7 | 48 | 2 | 713 | 0 |
| eco_ant_ctsss_2026-10-26_stopped | f53a2fe750fdd1a4 | none | - | - | - | stopped |
| eco_ant_g015_p116 | 47a8465452c7884e | d8faac082e0d47a8 | 43 | 1 | 619 | 0 |
| eco_ant_grt010_2026-10-27 | cdc11a62d27c8d13 | 5e221ae21f2e3e66 | 30 | 3 | 644 | 0 |
| eco_ant_grt010_p114 | 256ecfd64b1995d7 | d19c35dbe138eff4 | 48 | 2 | 666 | 0 |
| eco_ant_pl000_2026-10-27 | bc5b12271c97c3eb | 4418d69f2144a3f4 | 38 | 2 | 724 | 0 |
| eco_ant_pl005_2026-10-27 | b198a11e0f1ce05b | 3eb789702fadfe0c | 43 | 1 | 675 | 0 |
| eco_ant_t1525_p117 | df372df078e2a12a | 844364ccc55f10dc | 41 | 3 | 545 | 1 |
| eco_ant_t1550_p117 | 541679820350f4b7 | 6330ef9b863d0842 | 53 | 1 | 678 | 0 |
| eco_ant_t1575_p117 | acdc00adbca61ea5 | 8dad4df9c64ff9aa | 32 | 2 | 638 | 0 |

## Sources

- eco_lines.txt: for each folder the first 16 characters of the sha256 of in.odb and eco.odb, and the summary lines of eco.log.
- run_log.txt: the log of the 15.5 ns rounds, with their times, list hashes and the address pins of s1 and s2b.
- Slack of passes 2 to 4: final_layout_p119_t1550_2026-10-29. Slack before the ECO and of s2b: metrics.json of p119_final_t1550 and p119_final_t1550_s2b.
- Two replays of s2b give the same final netlist, DEF and ODB (rebuild_compare_s2b_2026-11-18, rebuild_compare_s2b_2026-11-28).
