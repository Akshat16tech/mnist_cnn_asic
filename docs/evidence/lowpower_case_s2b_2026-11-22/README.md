# Low-power case on s2b: where the power goes and what gating could reach

Numbers from the nom_tt_025C_1v80 power report of the s2b signoff STA (vectorless, 48.689 mW), the SRAM TT library, and earlier records; calc.py recomputes them (result.txt).

| item | value | source |
|---|---|---|
| SRAM macros | 26.862 mW, 55.2 % of total; internal power 26.6529 mW equals 11 macros x 2 clock pins x (rise + fall) 9.389093 pJ per edge at 15.5 ns, charged every cycle whatever the chip select | power report; sky130_sram_1kbyte_1rw1r_8x1024_8_TT_1p8V_25C.lib; activity_power_s2b_2026-11-18 |
| sequential | 8.252 mW, 16.9 % | power report |
| combinational | 7.804 mW, 16.0 % | power report |
| clock network | 5.771 mW, 11.9 % | power report |
| leakage | 0.2096 mW, 0.43 % of total; the macro share (0.2094 mW) is twice 11 x 0.009517 mW from the library, not explained here; hot corners not measured | power report; SRAM TT lib |
| enable flops | 2,607 of 2,758 before technology mapping (94.5 %), all clocked every cycle; the final netlist has 2,753 flops and no clock gating cells | enable_flops_s2b_2026-11-21 |
| idle power | 39.674 mW, 96.39 % of active | lowpower_idle_s2b_2026-11-21 |
| weight stream | 14,344 int8 weights per image, 3,586 words, 2.662 MB/s over 5.3882 ms | docs/HOST_INTERFACE.md, fsm_phase_clocks_s2b_2026-11-21 |
| host writes per image | 5,155 (1,568 pixel, 3,586 weight, 1 start) | docs/HOST_INTERFACE.md |
| weight wait | FC1 waits 11,121 clocks for weights: 45.6 % of FC1, 3.2 % of the inference | mac_efficiency_s2b_2026-11-20 |

The SRAM clock pins are the largest single term and need RTL clock gating or chip-select gating on the clock (a v2 change). Leakage is too small at nom_tt to act on.
