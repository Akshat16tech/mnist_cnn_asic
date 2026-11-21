# Routed track usage and macro channels of s2b

a13.py reads the final DEF of p119_final_t1550_s2b and the PDK LEF of sky130_sram_1kbyte_1rw1r_8x1024_8. It sums routed segment length per layer from NETS (SPECIALNETS and RECT patches skipped) in 25 um tiles, and converts it to track usage as length x track pitch / tile area, with the pitch taken from the DEF TRACKS lines. It also measures the gap from each macro side to the nearest macro or die edge and counts the placement rows inside each macro-to-macro gap. Commands are in COMMANDS.

## Parser check

On the parent p119_final_t1550 final DEF the script reads 1,225,395.1 um and 23,881 nets, against that run's route__wirelength 1,225,395 and route__net 23,881 (run_parent.log, diff 0.000 %).

## Wire length of s2b

The s2b DEF has 24,075 nets and 1,260,074.8 um of routed wire (run_s2b.log). The diff line in that log is against the parent value: the s2b final metrics.json still carries the parent's route__net and route__wirelength. The ECO's last detailed route total in xor_t1550_s2b_2026-11-19 is 1,260,074 um, which agrees with the DEF.

| layer | parent um | s2b um | change um |
|---|---|---|---|
| met1 | 499,871.8 | 524,119.1 | +24,247.3 |
| met2 | 561,084.0 | 571,936.2 | +10,852.2 |
| met3 | 102,583.5 | 108,195.2 | +5,611.7 |
| met4 | 59,835.4 | 53,925.5 | -5,909.9 |
| met5 | 2,020.3 | 1,898.9 | -121.4 |

li1 carries no routed signal wire. met1 and met2 hold 86.98 % of the s2b total.

## Track usage per 25 um tile

From usage_summary.txt, in percent of tracks: met1 mean 4.09, p99 35.13, max 42.85; met2 mean 6.04, p99 50.59, max 61.85; met3 mean 1.69, p99 31.17, max 54.48; met4 mean 1.14, p99 18.56, max 43.22; met5 mean 0.15, max 43.79. The figure is route_usage_s2b.png, with the 11 SRAM outlines drawn on each layer.

## Macro channels

From channels.txt. The side channels between the feature bank columns and the weight and image buffers are 40.12 um with 19.78 um of rows and 41.50 um with 21.16 um of rows, 158 to 165 rows each. The two weight buffers are 40.12 um apart with 19.78 um of rows. Inside each feature bank column the vertical gaps are 34.98, 37.70 and 43.14 um with 5 to 8 rows. Macro to die edge gaps are 70.38 to 95.01 um. The north row gap between feature bank 3 and the image buffer is 535.54 um with 515.20 um of rows.
