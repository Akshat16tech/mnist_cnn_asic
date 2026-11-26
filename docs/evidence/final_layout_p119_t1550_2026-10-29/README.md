# 15.5 ns layout p119_final_t1550_ant4: address slew open

This layout is not final. The SRAM address-pin slew target of D-060 (0.077 ns at max_ss) is not met: 201 of 220 address pins are above it, worst 0.3837 ns (u_img_buf.u_sram/addr0[4]). The post-route address ECO that p63 used was not run on p119. It is the next pass.

Not run on this layout yet: equivalence of the synthesis netlist against the final netlist, 9-corner STA with the SRAM estimate libraries, gate-level simulation (the short list before 2026-11-01; the 500-image run is pending), IR/EM at 15.5 ns and activity-based power.

The run folders are pnr/openlane/runs/p119_final_t1550 (full flow, config pnr/openlane/config_final_t1550.json, sha16 96b1c59800b8e5b8) and pnr/openlane/runs/p119_final_t1550_ant4 (resume after ECO pass 4). The synthesis netlist is sha16 a0bf2e0802fbd65d.

## Result (metrics_ant4.json)

| Check | Value |
|---|---|
| Setup WNS / TNS | +0.6406 ns (max_ss) / 0 |
| Hold WNS / TNS | +0.0587 ns (max_ff) / 0 |
| Max slew | 220 rows, all SRAM address pins. Against the D-060 target of 0.077 ns, 201 are above it at max_ss (worst 0.3837), 190 at nom_ss, 113 at max_tt, 83 at max_ff. Open, not covered by W-SLEW |
| Max cap, max fanout | 0, 0 |
| Antenna | 0 (605 diodes) |
| Route DRC, KLayout DRC | 0, 0 |
| LVS, XOR | 0, 0 |
| Power (vectorless) | 52.01 mW |
| Standard cells | 47,317 |

Setup / hold per corner: max_ss +0.6406 / +0.1547, nom_ss +1.0096 / +0.3078, min_ss +0.9007 / +0.4281, max_ff +4.4681 / +0.0587, min_ff +4.3323 / +0.0627. The tt corners are in metrics_ant4.json.

signoff_sta/ holds checks.rpt of the last stapostpnr step for all 9 corners. vbreak_ant4.txt splits its violator rows by pin class. Every row is a max-slew row on an SRAM address pin. digest_ant4.txt is log_digest over the flow run, the pass-4 ECO folder and the resume, with scripts/known_benign.txt. It reports 0 errors, 0 warnings and one signal (the VIOLATED rows, which come from the steps before repair and from those address pins).

## How the slew rows were closed

The flow run left non-address pins over the 0.75 ns SDC limit (SRAM din0 pins and a few standard-cell nets). Each ECO pass starts again from the same flow run (scripts/eco/antenna_post_route.sh with slew_buffers_v3.tcl), then the flow resumes from Odb.RemoveRoutingObstructions.

| Pass | List | Changes | Setup / hold after | Pins over 0.75 (non-address) |
|---|---|---|---|---|
| 2 | flow-run violators + 3 SRAM clock pins | 20 buffers | +0.6901 / +0.0610 | 15 |
| 3 | every non-address pin over 0.60 ns in the flow run (78 rows) | 59 (10 driver upsizes) | +0.7261 / +0.0694 | 1 (g_sram[3]/din0[4], 0.81, pushed over by the reroute) |
| 4 | all 64 feature-SRAM din0 pins, the 78 rows, pass-3 leftovers mapped back (122 rows) | 95 (65 SRAM buffers, 5 clock buffers, 22 upsizes, 3 net buffers) | +0.6406 / +0.0587 | 0 |

eco/ holds the pass-3 and pass-4 lists, the pass-4 eco.log and the two queue scripts. queue_log.txt is the queue's own log for passes 3 and 4.

scans/ holds the 0.60 ns rescans (margin_scan_v2.sh). Each one first repeats the report at 0.75 ns and must match the flow's checks.rpt at every corner before it lists anything. On the final layout, 16 pins remain between 0.60 and 0.66 ns, all at max_ss (scans/p119_final_t1550_ant4_m060.tsv). Six are inputs of din0 edge buffers and the rest sit on two nets one stage upstream of cells pass 4 upsized. All are at least 0.09 ns under the SDC limit. Another pass would only move the slow edge one stage further back and cost setup, so pass 4 is kept as the base for the address ECO.

MANIFEST.sha256 lists every file in this folder.
