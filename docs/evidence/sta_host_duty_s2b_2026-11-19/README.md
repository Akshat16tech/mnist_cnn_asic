# Host-model I/O STA of s2b at 45 and 55 percent clock duty

corrected_sdc.sh takes the nine host-model SDCs in io_budget_host_s2b_2026-11-17/sdc and makes two copies of each, with the clk waveform set to {0 6.975} (high for 45 percent of the 15.5 ns period) and {0 8.525} (55 percent). Nothing else in the SDC changes. Each copy is timed in OpenROAD with corner_duty.tcl from duty_cycle_s2b_2026-11-17, on the step 09 odb and the step 10 SPEF of the matching RC corner. The SRAM liberty for each corner is the one used in sta_est_9corner_s2b_2026-10-30/est_v3b: the estimate liberties at SS and FF, the PDK TT liberty at TT.

bash corrected_sdc.sh <outdir> <sky130A> docs/evidence/duty_cycle_s2b_2026-11-17/corner_duty.tcl

The script copy here filters the summary line with ' n_'. The run used 'n_', which also dropped in_setup and in_hold from that line, so results.txt was rebuilt from the RESULT lines in the 18 logs under sta/. The STA runs are the same.

Slacks in ns. The SRAM columns are paths to the 352 SRAM input pins and from the 176 dout pins.

| Corner | Duty | Setup | Hold | SRAM in setup | SRAM in hold | dout setup | dout hold |
|---|---|---|---|---|---|---|---|
| max_ff_n40C_1v95 | 45 % | 6.1757 | 0.0643 | 12.1530 | 0.1703 | 6.1757 | 7.1237 |
| max_ff_n40C_1v95 | 55 % | 4.6257 | 0.0643 | 12.1530 | 0.1703 | 4.6257 | 8.6737 |
| max_ss_100C_1v60 | 45 % | 0.7534 | 0.5359 | 7.1302 | 0.9182 | 2.6468 | 7.7205 |
| max_ss_100C_1v60 | 55 % | 0.7534 | 0.5359 | 7.1302 | 0.9182 | 1.0968 | 9.2705 |
| max_tt_025C_1v80 | 45 % | 5.2395 | 0.2766 | 10.7286 | 0.3973 | 5.2395 | 7.2707 |
| max_tt_025C_1v80 | 55 % | 3.6895 | 0.2766 | 10.7286 | 0.3973 | 3.6895 | 8.8207 |
| min_ff_n40C_1v95 | 45 % | 6.2892 | 0.0649 | 12.3752 | 0.1401 | 6.2892 | 7.1099 |
| min_ff_n40C_1v95 | 55 % | 4.7392 | 0.0649 | 12.3752 | 0.1401 | 4.7392 | 8.6599 |
| min_ss_100C_1v60 | 45 % | 1.4971 | 0.5318 | 7.5069 | 0.8295 | 2.7714 | 7.7675 |
| min_ss_100C_1v60 | 55 % | 1.2214 | 0.5318 | 7.5069 | 0.8295 | 1.2214 | 9.3175 |
| min_tt_025C_1v80 | 45 % | 5.3466 | 0.2596 | 11.0169 | 0.3533 | 5.3466 | 7.2803 |
| min_tt_025C_1v80 | 55 % | 3.7966 | 0.2596 | 11.0169 | 0.3533 | 3.7966 | 8.8303 |
| nom_ff_n40C_1v95 | 45 % | 6.2372 | 0.0705 | 12.2790 | 0.1554 | 6.2372 | 7.1159 |
| nom_ff_n40C_1v95 | 55 % | 4.6872 | 0.0705 | 12.2790 | 0.1554 | 4.6872 | 8.6659 |
| nom_ss_100C_1v60 | 45 % | 1.1435 | 0.5192 | 7.3149 | 0.8711 | 2.6938 | 7.7542 |
| nom_ss_100C_1v60 | 55 % | 1.1435 | 0.5192 | 7.3149 | 0.8711 | 1.1438 | 9.3042 |
| nom_tt_025C_1v80 | 45 % | 5.2863 | 0.2621 | 10.8842 | 0.3774 | 5.2863 | 7.2771 |
| nom_tt_025C_1v80 | 55 % | 3.7363 | 0.2621 | 10.8842 | 0.3774 | 3.7363 | 8.8271 |

All 108 slacks are positive. Worst setup is 0.7534 at max_ss and worst hold 0.0643 at max_ff, both equal to the 9-corner record. Worst dout setup is 1.0968 at max_ss with 55 percent duty.

At the TT and FF corners the worst setup path is the SRAM read, and its slack drops by 1.55 ns from 45 to 55 percent duty, which is 10 percent of the period. At max_ss and nom_ss worst setup does not change with duty. At min_ss with 55 percent duty the SRAM read becomes the worst setup path at 1.2214.

Hold at the SS corners is 0.5192 to 0.5359 here, against 0.1748 to 0.4419 in the 9-corner record, which used the SDC of record. The paths behind that change are not reported by this run.
