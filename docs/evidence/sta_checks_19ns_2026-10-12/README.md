# STA check types and parasitic annotation on the 19 ns signoff database (2026-10-12)

OpenSTA on p63_19ns_eco (final odb and SPEF), same setup as the signoff estimate STA: the corner templates of
docs/evidence/clock_period_eco2_2026-09-30, the SS or FF SRAM estimate library, syn/constraints.sdc, propagated
clocks. Commands: report_parasitic_annotation -report_unannotated and report_check_types -recovery -removal
-min_pulse_width -max_slew -max_capacitance -max_fanout -violators, at max_ss_100C_1v60 and min_ff_n40C_1v95
(*.tcl, *.log, check_summary.txt).

## Check types

- Recovery, removal, min pulse width, max capacitance and max fanout: 0 violators at both corners.
- Max slew: 220 violators at max_ss and 0 at min_ff, all SRAM addr0/addr1 pins against the vendor 0.04 ns limit
  (W-SLEW; the project target is 0.077 ns at max_ss, met with worst 0.0739 ns in docs/evidence/eco_19ns_2026-10-08).

## 238 unannotated drivers, all without a timing path

| drivers | count | why they have no parasitics |
|---|---|---|
| clkload* outputs | 106 | CTS dummy loads: the output pin is in no net of the final DEF |
| tie cells (sky130_fd_sc_hd__conb_1) | 44 | constant drivers: no switching, no timing path (pins per driver in unannotated_classified.tsv) |
| SRAM dout0[0..7] | 88 | 11 macros x 8 bits; port 0 is write-only in this design and reads use dout1, so dout0 is in no net |

0 partially unannotated drivers at both corners; the list of 238 names is the same at both corners and equals
unannotated_drivers.txt. Per-driver master and net status: unannotated_classified.tsv (from the final DEF, classify_unannotated_drivers.sh).
RTL proof that no logic reads port 0: rtl_dout_check.txt. The 2026-10-05 SDF gate-level README counts the same
number, 88 implicit _NC nets on SRAM dout pins: xref_2026-10-05.txt.
