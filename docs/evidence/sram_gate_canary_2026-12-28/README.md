# Antenna check with and without gate areas on the SRAM pins

The final layout has a gate area on all 34 SRAM input pins and 0 nets with an antenna violation. The same check on the layout before the ECO shows why the areas matter: the vendor LEF has none, and check_antennas skips a net that has no gate area.

| Database | SRAM input pins with a gate area | Nets with a violation |
|---|---|---|
| before the ECO, as read | 0 of 34 | 32 |
| before the ECO, areas added in memory | 34 of 34 | 36 |
| final layout, as read | 34 of 34 | 0 |

So a run without the areas would leave 4 nets unreported.

Files: results.txt, the three logs, inputs.sha256 with the hash of each database. The script is scripts/checks/sram_gate_canary.tcl; it writes nothing back.
