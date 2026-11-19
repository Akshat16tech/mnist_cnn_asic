# 9-corner STA of s2b with the SRAM estimate liberties

est_v3b has one Tcl script and one log per corner. Each script reads the final s2b odb and SPEF, syn/constraints_t1550.sdc, the standard-cell liberty of the corner and one SRAM liberty. The six SS and FF corners use the estimate liberties of sram_corner_est_sta_2026-10-06. The three TT corners use the PDK TT liberty, as the flow does. common.tcl reports worst slack, TNS and the slack into and out of the SRAM pins by class.

Two clocks are defined and one is propagated: clk is propagated and vclk_host is virtual. Setup and hold TNS is 0 at all 9 corners, with no endpoint below 0.

| Corner | Worst setup (ns) | Worst hold (ns) |
|---|---|---|
| max_ss_100C_1v60 | 0.7534 | 0.1748 |
| nom_ss_100C_1v60 | 0.9968 | 0.3236 |
| min_ss_100C_1v60 | 0.8889 | 0.4419 |
| max_tt_025C_1v80 | 3.7417 | 0.2639 |
| nom_tt_025C_1v80 | 3.6474 | 0.2793 |
| min_tt_025C_1v80 | 3.5722 | 0.2709 |
| max_ff_n40C_1v95 | 4.4578 | 0.0643 |
| nom_ff_n40C_1v95 | 4.3836 | 0.0705 |
| min_ff_n40C_1v95 | 4.3267 | 0.0649 |

At the SRAM pins, the lowest setup slack into an input is 7.1302 ns (address, max_ss), the lowest hold slack into an input is 0.1401 ns (csb, min_ff), and the lowest setup slack from dout is 1.8718 ns (max_ss). The dout paths are the half-cycle reads.

checks_2026-11-17 adds check_timing at four corners. It reports 44 unconstrained endpoints. endpoint_trace.py and endpoint_cause.py follow each one back to its driver: 33 are tied low (the 32 constant AXI outputs and _29161_/D) and 11 are tied high (wmask0 of the 11 SRAMs). endpoint_cause.txt lists all 44.
