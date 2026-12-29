# Power analysis

One image costs 221.77 uJ at the typical corner: 41.159 mW on average over 5.3882 ms. The activity behind it was simulated on the final netlist with the delays of the layout ([activity_power_s2b_2026-11-18](../evidence/activity_power_s2b_2026-11-18)). The 11 SRAMs take 26.862 mW of it.

![Energy, clocks and power of each phase of one image](../figures/12_power_analysis/02_fig_energy_phase_s2b.png)

## From a simulation to an energy

Image 0 ran through the gate-level netlist, and the signals were recorded in a window of each phase. The power tool read each window, and the phases were added up by their clock counts ([activity_power_phases_s2b_2026-11-21](../evidence/activity_power_phases_s2b_2026-11-21)). The two convolution phases take 61.7222 and 138.1957 uJ of the total. Images 340 and 460 were run on the conv2 window as a check. They give 40.873 and 40.910 mW against 41.027 mW for image 0 ([activity_power_corners_s2b_2026-11-18](../evidence/activity_power_corners_s2b_2026-11-18)).

| Corner | Average, mW | Energy per image, uJ |
|---|---|---|
| ss, 1.60 V, 100 C | 38.378 | 206.79 |
| tt, 1.80 V, 25 C | 41.159 | 221.77 |
| ff, 1.95 V, -40 C | 43.209 | 232.82 |

Without a simulation the tool assumes a switching rate, and the typical total is then 48.6888 mW. That is higher than any measured window at this corner. The voltage drop on [page 09](09_power_ir.md) uses the assumed rate at the fast corner, 52.68 mW, so it is on the high side of both.

## Where it goes

![Power by cell group and power type at nom_tt, by phase of image 0](../figures/12_power_analysis/01_fig_power_breakdown_s2b.png)

Holding all data still while the clock runs leaves 39.6744 mW ([lowpower_idle_s2b_2026-11-21](../evidence/lowpower_idle_s2b_2026-11-21)). The block pays for its clock, and the data adds about 1.5 mW.

Of the 48.6888 mW, 26.6529 mW is energy at the SRAM clock pins. The SRAM library charges 9.389093 pJ per clock edge in every state, whether a port is selected or not, and 44 edges per cycle at 15.5 ns give that number ([lowpower_case_s2b_2026-11-22](../evidence/lowpower_case_s2b_2026-11-22)).

This version has no clock gating. Gating is a change to the RTL, so it brings a new verification, synthesis and layout, and it is item 5 of the next revision ([REDESIGN.md](../REDESIGN.md)). An RTL simulation shows what there is to gain: 791,102 of 7,647,794 port cycles are selected, 10.3 %. Charging those alone gives 14.8555 uJ per image in place of 143.6117 uJ. That assumes a port that is not selected costs nothing, which is not measured ([sram_port_counts_s2b_2026-12-25](../evidence/sram_port_counts_s2b_2026-12-25)).

![SRAM power by phase, with every port charged and with the selected ports charged](../figures/12_power_analysis/06_fig_sram_power_ports_s2b.png)

## What the SRAM number rests on

The PDK has power data for the SRAM at one condition, 1.8 V and 25 C. The table above therefore uses the same 26.862 mW at all three corners. Scaling the clock-pin part with the square of the voltage would give 31.28 mW at 1.95 V and 21.06 mW at 1.60 V. Both are assumptions, and no total here uses them ([lowpower_case_s2b_2026-11-22](../evidence/lowpower_case_s2b_2026-11-22)).

The tool reports 0.2094 mW of leakage for the SRAMs, twice the 0.1047 mW that the library adds up to. The cause is not known. The totals keep the reported value, the higher of the two; all leakage together is 0.43 % of the 48.6888 mW ([lowpower_case_s2b_2026-11-22](../evidence/lowpower_case_s2b_2026-11-22)). On a chip, the supply current with the clock stopped settles it, and that is the first measurement in the [bring-up plan](../VERIFICATION.md#bring-up-plan).

## Limits

- The activity comes from the slow-corner simulation of one image. The other corners reuse it.
- In the conv1 window 1,255 of 24,271 output pins have unknown activity, 176 of them SRAM outputs. Switching the loaded SRAM outputs in every clock would add at most 0.0532 mW ([activity_power_s2b_2026-11-18](../evidence/activity_power_s2b_2026-11-18)).
- Loading the pixels comes before the start and is not in the 221.77 uJ. It takes 3.8969 uJ more ([pixel_load_power_s2b_2026-12-25](../evidence/pixel_load_power_s2b_2026-12-25)).
