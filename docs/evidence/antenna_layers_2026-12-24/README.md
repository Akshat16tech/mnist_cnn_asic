# Antenna violations by layer before the ECO

Counts from the check_antennas reports of p119_final_t1550, the parent run of the layout of record. Step 39 is after global routing and step 47 after detailed routing; step 42 repaired antennas in between.

| Report | Nets | Pins | met1 | met2 | met3 | met4 | met5 |
|---|---|---|---|---|---|---|---|
| Step 39 | 139 | 165 | 95 | 20 | 50 | 2 | 2 |
| Step 47 | 32 | 36 | 18 | 3 | 13 | 2 | 0 |

The layer columns count one entry for each pin and layer over its limit, so a pin that is over on two layers counts twice. The totals match what the tool prints in its logs. After the ECO route the check found 47 nets and 55 pins, and the ECO repaired them to 0 (eco_chain_s2b_2026-11-17/eco.log). The ECO also counts nets whose only gates are SRAM pins, which the flow skips (docs/WAIVERS.md, W-ANT), so its counts are on a different basis.

antenna_layers.py REPORT... prints the counts; layers.txt is its output with the first 16 characters of the sha256 of each report. The reports are not in git.
