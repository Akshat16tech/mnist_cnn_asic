# Die size record

The die of record is 2084.08 x 2058.56 um, the ring floorplan at 16.4 % standard-cell utilization in s2b (16.3 % in the ring trial, D-072). The earlier die trials in docs/qor.csv, all at a 30 ns clock (qor_die_rows.csv):

| Run | Die (um) | Cells | Std-cell util | Setup WS (ns) | Hold WS (ns) | Antenna nets |
|---|---|---|---|---|---|---|
| fpsweep_1_die2200_grid700 | 2200, grid | 95,061 | 0.150 | -15.334 | +0.096 | not recorded |
| w11_die2200_fn_38b63d5 | 2200 | 52,363 | 0.117 | +11.863 | -1.592 | not recorded |
| sw_die2400_2481a71 | 2400 | 81,269 | 0.112 | +11.631 | -1.532 | not recorded |
| sw_die2600_2481a71 | 2600 | 95,492 | 0.093 | +11.623 | -1.807 | not recorded |
| sw_die2800_15e10e6 | 2800 | 111,225 | 0.104 | +10.589 | -1.723 | not recorded |
| p3_die2200_877d835 | 2200 | 53,847 | 0.121 | +11.461 | +0.112 | 9 |
| p3_die2200_7178e6d | 2200 | 53,822 | 0.121 | +11.647 | +0.134 | 7 |
| p3_die2200_rsz_8e8feb4 (floorplan winner) | 2200, ring | 53,822 | 0.121 | +11.647 | +0.134 | 7 |
| p3_die2100_ring_fn_7fb0814 | 2100, ring | 48,590 | 0.143 | +11.404 | +0.117 | 22 |
| p3_die2100_grid_n_7fb0814 | 2100, grid | 47,519 | 0.142 | +12.105 | +0.078 | 28 |

The 2100 um trials met timing with more antenna nets (22 ring, 28 grid) than the 2200 um ones (7, 9; 7 on the winner). The die of record is smaller than every trial above. No run was made below it. D-025 ruled out a shrink to 1700 um by arithmetic only: demand falls 43 % and routing capacity 74 %.
