# Cells per flow stage, two high-fanout nets and the resized cells

The logic cell count goes from 17,305 after global placement to 24,051 in the final layout, and their area from 200,353.4 to 265,424.6 um2. The counts are read from the databases of the parent run p119_final_t1550 and of p119_final_t1550_s2b (stage_account.txt, lines ACC). Flops, buffers and clock buffers are in the count.

| Database | Logic cells | Area, um2 | Antenna diodes |
|---|---|---|---|
| step 27, global placement | 17,305 | 200,353.4 | 0 |
| step 31, design repair after placement | 20,492 | 223,197.8 | 0 |
| step 34, clock tree | 20,902 | 228,734.4 | 0 |
| step 36, timing repair after the clock tree | 23,289 | 252,594.8 | 0 |
| step 40, design repair after global routing | 23,434 | 254,616.7 | 0 |
| step 43, timing repair after global routing | 23,857 | 258,843.3 | 490 |
| final layout, after the ECO | 24,051 | 265,424.6 | 615 |

The 24,051 logic cells, 615 diodes and 22,782 taps add up to the 47,448 standard cells of the layout. The ECO added 194 buffers and 125 diodes to step 43.

The metrics.json of the parent run says 443 diodes. No database of step 42 has that number and step 43 has 490, so 443 is not traced (diodes_step42.txt).

The spacer count of the final database, 129,377, includes the fill and is not comparable with the 5,250 of the earlier steps.

## High-fanout nets

Design repair at step 31 split both nets. Net _11016_ had 1,460 loads and has 1 after it; rst_synced had 297 and has 2. The lines FAN count the pins of a net with its driver, so they read 1461 and 2, and 298 and 3.

## Resized cells

Of the 17,305 cells of the synthesis netlist, 17,261 are in the final netlist under their name and 44 are not. 14,430 of the 17,261 have another master there. The 20 most frequent changes are in resize_summary.txt; 18 of them go from drive 2 to drive 1 and cover 9,937 cells.

## Six endpoint flops

| Flop | At step 27 | In the final layout | Net at D | Net at Q |
|---|---|---|---|---|
| _29279_ | dfxtp_2 | dfxtp_4 | _00359_ | u_fsm.rq_x_r[4] |
| _29726_ | dfxtp_2 | dfxtp_4 | _00806_ | u_fsm.rq_prod_r[49] |
| _29361_ | dfxtp_2 | dfxtp_2 | _00441_ | u_fsm.pool_ch[0] |
| _29364_ | dfxtp_2 | dfxtp_1 | _00444_ | u_fsm.pool_ch[3] |
| _29804_ | dfxtp_2 | dfxtp_1 | _00851_ | u_conv.wbank_1[0][1] |
| _29162_ | dfstp_2 | dfstp_2 | u_rst_sync.sync_ff[0], net3379 from step 36 on | rst_synced |

## Inputs

acct.tcl ran in OpenROAD on each database. The databases are in inputs.sha256: 766918bb6af7921f is step 43, where the ECO starts, and ed0ce8b332ab6f4a is the final layout. The resized cells come from a join by instance name of the synthesis netlist a0bf2e0802fbd65d and the final netlist 23871c2910780f15. The runs are not in git.
