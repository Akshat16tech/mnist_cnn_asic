# Signoff audit of p63_19ns_eco (2026-10-13)

Read-only audit of the signed-off database p63_19ns_eco (GDS sha256 eb52d9123cbb14a0..., DEF 417bf6d73f46efb8...): every violation and error count, every negative slack, the signoff reports and every warning or error message in the logs, each mapped to a row of docs/WAIVERS.md. The database was not changed.

| Item | Corner | Value | Mapped to |
|---|---|---|---|
| KLayout DRC, XOR, antenna nets and pins, route DRC, illegal overlap, LVS counts | - | 0 (LVS: circuits match uniquely, 24,367 devices and 24,265 nets on both sides) | - |
| Hybrid Magic DRC | - | 0 (p63_hybrid_mdrc.out; the signoff resume has no Magic DRC step) | LIM-11 to LIM-18 |
| Setup | 9 corners | worst +2.9342 ns (max_ss), TNS 0 | - |
| Hold | 9 corners | worst +0.0458 ns (max_ff, SRAM estimate libraries); flow +0.0555 ns | B1 in the risk register |
| Max cap, max fanout, min pulse width | 9 corners | 0 violators (worst min pulse width +7.4931 ns, max_ss) | - |
| Max slew | ss / tt / ff | 220 / 119, 106, 85 / 0, all SRAM address pins; worst 0.0739 ns (max_ss) | W-SLEW |
| Unannotated drivers | 9 corners | 238, 0 partially annotated | A6 in the risk register |
| Disconnected pins | - | 88 = dout0[7:0] on the 11 SRAMs (port 0 is write-only); 0 critical | A6 in the risk register |
| Unconstrained endpoints | 9 corners | 44, all driven by conb_1 tie cells: 32 constant outputs, wmask0[0] on 11 SRAMs, _28526_/D | LIM-14 |
| Recovery and removal | 9 corners | no checks exist: set_false_path from the rst port; the only async pins are SET_B of the 2 reset-synchronizer flops | W-RSTSYNC |
| Clock gating, min period, max skew | 9 corners | no checks exist (no clock-gating cells, no constraints) | - |
| Power grid | - | VDD and VSS: all shapes connected; grid violation count 0 | - |
| Static IR | ff 1.95 V | 1.338 mV worst on VSS (1.49 % of 90 mV) | W-IR |
| Metal density | - | 0 violations of the maximum-density deck; coverage li1 0.265, met1 0.164, met2 0.097, met3 0.032, met4 0.083, met5 0.141 | W-DENSITY |
| Log messages | - | 56 unique; 0 unclassified with scripts/known_benign.txt of this commit | known_benign, W-SLEW, W-LONGWIRE, W-TIEANT, LIM-14 |

## Method

- STA: OpenSTA in OpenROAD ad808fd on the final odb with the flow SPEF of each corner, syn/constraints.sdc, propagated clocks. SS and FF corners read the SRAM estimate libraries (docs/evidence/sram_corner_est_sta_2026-10-06/lib), TT corners the vendor TT library. Tcl in sta_tcl/, logs in sta_logs/.
- Commands: report_check_types (violators and worst) for max slew, max capacitance, max fanout, min pulse width, min period, recovery, removal, clock gating setup and hold, max skew; check_setup -verbose with every option; report_parasitic_annotation -report_unannotated; check_power_grid on VDD and VSS.
- Disconnected pins: DEF NETS against the 50 signal pins of the SRAM LEF.
- Density: met_min_ca_density.lydrc from the open_pdks 0fe599b2 KLayout folder, lines 63-134 in density_deck_63_134.txt. It computes 1 - (layer area / area of layer 235/4) and fails below 0.4 (li1 to met4) or 0.24 (met5), so it bounds maximum density only.
- Logs: every .log and .out file of the p51_19ns run (the flow up to detailed routing that fed the ECO), the ECO working folder p63_19 and the p63_19ns_eco signoff resume.

## Mistakes during the audit (kept in the scripts)

- The first log classifier matched only the first 160 characters of a line, so messages with long paths stayed unclassified (fixed in audit_density_and_logs.sh).
- The first inventory listed only W- waiver IDs and reported the 44 unconstrained endpoints and the empty recovery/removal check as new; LIM-14 and W-RSTSYNC already covered both.
- The first density step stopped because three files in the deck folder mention density (one belongs to gf180mcu).
