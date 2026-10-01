# Standalone TNS at 9 corners, with a negative control (2026-10-02)

Question: the standalone timing table (signoff_checks_eco2_2026-09-30/packB/sta_table.txt) shows the
flow's TNS and says the standalone TNS is "0 by definition" because every worst slack is positive.
Does the standalone script report TNS 0 when asked directly, and can that column show anything else?

What this standalone run is: the same OpenSTA engine (OpenROAD ad808fd) reading the same final ODB,
the same extracted SPEF per RC corner and the same syn/constraints.sdc as the flow, through its own
script. It shows the flow's timing numbers are reproducible from the signoff database. It is not a
second-tool signoff.

Method: each committed per-corner script packB/sta_<corner>.tcl was copied with two lines changed:
it prints total and worst negative slack (sta::total_negative_slack_cmd, sta::worst_slack_cmd, both
for max and min) and runs report_tns, instead of sourcing sta_b.tcl; output goes to a scratch folder
(tns_<corner>.tcl). The tenth script is the STA canary (docs/evidence/sta_canary_2026-10-02): the same
max_ss setup with the clock period cut from 30.0 to 27.0 ns.

Result (10 runs, all rc 0, 93 s in total; tns_table.txt is generated from the logs and checked
against sta_table.txt):
- 9 signoff corners: setup TNS 0.0000 and hold TNS 0.0000; worst setup and hold slack equal to
  sta_table.txt to 4 decimals at every corner (max_ss 1.4465 / 0.4891, max_ff 11.4087 / 0.0893).
- Canary at 27.0 ns: worst setup -1.5535 ns, setup TNS -4.8226 ns, hold TNS 0.0000. report_tns
  prints -4.8226 there and 0.0000 in the other 9 runs, so the zeros are measured, not assumed.

Files: tns_*.tcl, tns_*.log, tns_table.txt, MANIFEST.sha256.
