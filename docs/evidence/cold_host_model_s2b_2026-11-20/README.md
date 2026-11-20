# Cold-slow corner with a host clock model from the cold tree

The cold-slow check (corner_checks_s2b_2026-11-18) gave worst hold -0.2849 ns at ss_n40C_1v60, 15.5 ns, on an input-to-register path. The SDC of record gives the virtual host clock vclk_host the latency of the s2b tree measured at min_ff (early) and max_ss (late), 0.9155 and 3.2996 ns. The same flop clock arrivals at the cold corner are much later.

Both runs use vclk_host_s2b_2026-11-17/corner.tcl with the ss_n40C_1v60 cell library, the SRAM SS 1.6 V 100C estimate library, the final odb and the max SPEF.

1. SDC of record (cold_sdc_of_record.log.txt): reproduces the recorded cold numbers, setup -1.0869 ns and hold -0.2849 ns. The flop clock arrivals of this run (cold.sinks.gz, 2,753 flops) give early 2.8533 ns and late 3.9826 ns.
2. constraints_t1550_cold.sdc, the SDC of record with only the two vclk_host latency lines set to 2.8533 and 3.9826 (cold_tree_host.log.txt): input hold +1.6529 ns, worst hold +0.8136 ns (register to register), input setup +0.9099 ns.

| Result (ns) | SDC of record | Cold-tree host model |
|---|---|---|
| Worst setup | -1.0869 | -1.0869 |
| Worst hold | -0.2849 | +0.8136 |
| Input setup | +1.5929 | +0.9099 |
| Input hold | -0.2849 | +1.6529 |
| Output setup / hold | +3.0353 / +4.2000 | +3.0353 / +4.2000 |

The cold hold failure comes from the host clock model, not from the layout. The cold setup failure is register to register and does not change with the host model.
