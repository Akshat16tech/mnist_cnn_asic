# STA canary: a 3.0 ns tighter clock moves the signoff worst path by exactly 3.0 ns (2026-10-02)

Question: does the Pack B timing script that signed off so_ef854d9_eco2 (worst setup +1.446 ns at
max_ss_100C_1v60, docs/evidence/signoff_checks_eco2_2026-09-30/packB) read the SDC it is given, and
does its slack follow the clock period exactly?

Method: a copy of syn/constraints.sdc with line 121 changed from -period 30.0 to -period 27.0
(sdc_diff.txt is the only difference). The committed packB/sta_max_ss_100C_1v60.tcl was copied with
two lines changed: read_sdc points at the copy, and the output folder (sta_canary.tcl). Same ss
Liberty, SRAM Liberty, final ODB, max SPEF, set_propagated_clock and scripts/signoff/pack_b/sta_b.tcl;
run from the repository root under timeout 900.

Expected before the run: the only SDC exception is set_false_path -from [get_ports rst], and the
I/O delays (6.0/0.3/0.0 ns) and clock uncertainty (0.5/0.25 ns) are absolute numbers. So every setup
slack falls by exactly 3.0 ns, the worst path stays the same, and hold slack and the minimum period
do not change.

Result (rc 0, 12 s):

| | signoff, 30.0 ns | canary, 27.0 ns |
|---|---|---|
| worst setup slack (RESULT ws setup) | 1.4465 | -1.5535 |
| worst hold slack at max_ss | 0.4891 | 0.4891 |
| period_min | 28.55 | 28.55 |
| worst setup path | _42633_ to _42816_ | _42633_ to _42816_ |
| capture edge / data required | 30.000 / 32.218 | 27.000 / 29.218 |
| data arrival | 30.771 | 30.771 |

out/worst_setup_max_ss_100C_1v60.rpt line 158: "-1.554 slack (VIOLATED)". The timing check reads
the SDC it is given and reports a violation by exactly the amount the period was cut.

Limits: one corner (max_ss, max RC); exercises setup only. Hold is unchanged by design of the test.

Files: sdc_diff.txt, constraints_canary.sdc, sta_canary.tcl, out/ (log and reports), MANIFEST.sha256.
