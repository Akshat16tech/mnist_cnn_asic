# Doubled coupling at max_ss with the host clock of the same tree

si_coupling_s2b_2026-11-19 gives setup -0.7838 ns and hold -0.1283 ns at max_ss with all coupling capacitance doubled. The hold path starts at the input s_araddr[0]. The SDC of record launches inputs from vclk_host, whose latency is a fixed 0.9155 ns early and 3.2996 ns late. Doubling the coupling moves the clock tree of the block and leaves those two values where they are.

Two STA runs, layout unchanged: final odb, max SPEF with every coupling capacitor times 2, ss_100C_1v60 cells, SRAM SS 1.6 V 100 C estimate library.

1. SDC of record. It reproduces -0.7838 and -0.1283 ns. The clock reaches the 2,753 flops of this run between 2.8635 and 3.9138 ns.
2. sdc_x2tree.sdc: the SDC of record with the two vclk_host latency lines set to 2.8635 and 3.9138 ns.

| Worst slack (ns) | SDC of record | Host clock of the same tree |
|---|---|---|
| Setup | -0.7838 | -0.7838 |
| Hold | -0.1283 | +0.8080 |
| Input setup | +1.3569 | +0.7427 |
| Input hold | -0.1283 | +1.8197 |
| Output setup | +3.2796 | +3.2796 |
| Output hold | +4.0000 | +4.0000 |

The negative hold comes from the fixed host latency. With the host on a clock that moves with this tree, the worst hold path is _29363_ to _29364_, register to register. Setup is register to register, _29279_ to _29726_, and stays at -0.7838 ns.

Limits:

- The second run assumes a host at the same corner whose clock tree is slowed by coupling as much as this one. A host clock that does not track gives the first column.
- One corner, max_ss. The other 8 were not rerun with a new host latency.
- Doubled coupling is a bracket. OpenSTA has no crosstalk analysis.
- syn/constraints_t1550.sdc is unchanged.

Files: host.tcl (vclk_host_s2b_2026-11-17/corner.tcl followed by pg.tcl), the log and flop clock arrivals of both runs, sdc_x2tree.sdc, and made.sha256 with the hashes of the work folder, the scaled SPEF (x2.spef) included. The scaled SPEF is made by si_coupling_s2b_2026-11-19/si_scale.py and is not in git.
