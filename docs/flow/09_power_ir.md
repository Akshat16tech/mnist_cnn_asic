# IR drop and electromigration

At the fast corner, 1.95 V and 52.68 mW, the supply drops by 1.99 mV on VDD and 2.00 mV on VSS at the worst cells. Together that is 3.99 mV, 13.3 % of the 30 mV set aside for static drop ([ir_em_s2b_210_2026-11-28](../evidence/ir_em_s2b_210_2026-11-28), [ir_budget_s2b_2026-11-19](../evidence/ir_budget_s2b_2026-11-19)). The drop on a clock edge is an estimate, not a measurement, and stays open as W-IR.

![Static IR of s2b, VDD and VSS, ff 1.95 V, 52.68 mW without simulated activity, 210 met5 sources, one color scale](../figures/09_power_ir/02_fig_ir_maps_s2b.png)

[The same run with a color scale per net](../figures/09_power_ir/01_fig_ir_map_s2b.png) has the check scripts.

## The number depends on where the current enters

The block has no pads, so the analysis has to assume where a parent chip feeds it. Three assumptions were run:

| Where the supply enters | Worst VDD, mV | Worst VSS, mV |
|---|---|---|
| along the straps, every 12 tracks | 0.284 | 0.320 |
| 224 strap ends, 14 of them at breaks inside the core | 1.79 | 1.73 |
| 210 sources, without those 14 | 1.99 | 2.00 |

An earlier model used 224 sources. Fourteen of them turned out to sit at breaks of the met5 straps inside the core, which a parent does not feed from the edge. They were removed, and the higher numbers are the ones quoted (W-IR in [WAIVERS.md](../WAIVERS.md)).

The VSS result also moves between runs of the same input: 1.959 to 2.001 mV over seven runs, while VDD repeats exactly. The quoted value is the worst of the seven ([ir_em_s2b_210_2026-11-28](../evidence/ir_em_s2b_210_2026-11-28)).

These numbers use the default switching activity of the tool. With the recorded activity of one window, image 1 in the second convolution phase, the power is 43.39 mW, and the drop is 1.36 mV on VDD and 1.37 mV on VSS, 2.73 mV together. The SRAMs draw 26.862 mW in both cases, so the difference is in the logic. It is one window and not a worst case, and repeat runs of the record moved VSS by up to 0.04 mV. It is also a static result: W-IR stays open for the dynamic drop ([ir_activity_s2b_2026-12-27](../evidence/ir_activity_s2b_2026-12-27)).

![Static IR drop of VDD and VSS with the default activity and with image 1 in the conv2 window, one color scale](../figures/09_power_ir/05_fig_ir_activity_s2b.png)

![Static drop over the supply points of all cells](../figures/09_power_ir/04_fig_ir_hist_s2b.png)

## Electromigration

| Part | Worst share of its limit | Evidence |
|---|---|---|
| Power grid, single via between met4 and met5, VSS | 26.9 % | [pg_checks_s2b_2026-12-22](../evidence/pg_checks_s2b_2026-12-22) |
| The same on VDD | 22.9 % | [pg_checks_s2b_2026-12-22](../evidence/pg_checks_s2b_2026-12-22) |
| Signal and clock nets, RMS bound | 63.8 % | [em_signal_clock_s2b_2026-11-22](../evidence/em_signal_clock_s2b_2026-11-22) |

No net and no grid segment is over its limit. The signal check covers 24,031 nets and assumes the narrowest wire and a full swing in every clock, so it errs on the high side. Peak current was not checked. The grid currents come from default switching activity, not from an image.

## The clock edge

Flops and SRAMs draw their charge at the clock edge, in a fraction of the period. Two estimates bound what that does. With a grid resistance taken from the static run and 4.4273 nF of decap cells, the drop is 6.85 to 52.62 mV. If the grid delivers nothing during the edge and the decap has to supply it all, the worst case is 72.28 mV, over the 60 mV set aside ([droop_s2b_2026-12-22](../evidence/droop_s2b_2026-12-22)).

The SRAM clock pins alone, with the decap as their one source, would take 25.92 mV per edge ([decap_droop_s2b_2026-11-19](../evidence/decap_droop_s2b_2026-11-19)).

Lumped hand estimate: the decap near each SRAM alone allows 49.38 to 65.01 mV of drop; five of the 11 SRAMs, the highest included, are over the 60 mV share. It counts the decap within 50 um of each SRAM and rests on two assumptions: capacitance is proportional to decap sites, and the charge per edge is split evenly over the 11 SRAMs. Charge from the grid is left out, so this stays an open point of W-IR ([decap_local_s2b_2026-12-27](../evidence/decap_local_s2b_2026-12-27)).

Both rest on assumed pulse widths, and the split of 30 mV static and 60 mV dynamic is itself an assumption: 90 mV is 5 % of 1.8 V, not a number from a system ([ir_budget_s2b_2026-11-19](../evidence/ir_budget_s2b_2026-11-19)). W-IR stays open for that reason. A dynamic analysis with the activity of a real image would replace the estimate, and it needs a setup that this flow does not have. If it confirmed a drop over the share, more decap or a denser grid would change the layout.

## What a lower supply does

Timing is signed off down to 1.60 V at the cells, so a parent has to hold the pins above that by the drop on this page. At 1.40 V the logic no longer meets setup, -5.2999 ns, and that voltage is not claimed ([sta_supply_1v40_s2b_2026-12-23](../evidence/sta_supply_1v40_s2b_2026-12-23)). The SRAM has no timing library for 1.40 V, and the run used the 1.60 V estimate for it.
