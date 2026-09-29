Run 10 final read: so_ef854d9 (inputs ef854d9), 2026-09-29, Steps 645 to 647

Source: pnr/openlane/runs/so_ef854d9/final/metrics.json, copied here as metrics.json (289 keys). metrics_extract.txt holds the 116 signoff and QoR keys. The final timing and DRV numbers come from the only post-route STA step, 56-openroad-stapostpnr, so they equal the post-route read.

Signoff checks: route DRC 0, KLayout DRC 0, LVS 0, XOR 0. The flow did not run Magic DRC (RUN_MAGIC_DRC false, LIM-18); the hybrid Magic DRC runs on the post-ECO database.

Timing with full OCV derate at 9 corners: worst setup +1.671 ns (max_ss_100C_1v60), worst hold +0.095 ns (max_ff_n40C_1v95), TNS 0 and 0 violations at every corner. Max cap 0 and max fanout 0 at every corner.

Max slew (slew_split.txt, parsed from each corner's checks.rpt; row counts equal the metrics at all 9 corners):
1. SRAM pins against the vendor 0.040 ns table limit: 220 at each ss and tt corner, 205, 200 and 198 at max, nom and min ff (LIM-15).
2. Standard-cell pins against 0.75 ns: 10 at each ss corner, 0 at tt and ff. They are 3 driver outputs and their loads: _28570_ (0.890 ns at max_ss), _20462_ (0.793 ns) and _28639_ (0.763 ns). These 3 drivers get x2 upsizing in the antenna ECO.

Other: antenna 41 nets and 50 pins before the ECO; disconnected pins 88 (critical 0); instances 58,522; wirelength 1,391,870 um; power__total 22.768 mW (corner not confirmed for this run); worst IR drop 0.162 mV with ideal sources, not a signoff number; detailed-route DRC by iteration 16,259, 7,594, 6,729, 506, 12, 0.

Not in this read: the antenna ECO, Magic DRC, IR drop with real pad sources, EM.
