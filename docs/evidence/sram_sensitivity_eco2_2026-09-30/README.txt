SRAM timing sensitivity on so_ef854d9_eco2 (2026-09-30)

Purpose: how far the SRAM macro timing could move from its only Liberty file
(TT_1p8V_25C) before a path fails. Supports DECISIONS.md LIM-01.

Inputs: pnr/openlane/runs/so_ef854d9_eco2/final (odb; SPEF max and min),
syn/constraints.sdc, OpenROAD ad808fd, PDK volare 0fe599b2.

Files
- max_ss_100C_1v60_setup.tcl/.log.txt  ss std-cell lib + SRAM TT lib, max SPEF, setup sweep
- min_ff_n40C_1v95_hold.tcl/.log.txt   ff std-cell lib + SRAM TT lib, min SPEF, hold sweep
- max_ff_n40C_1v95_hold.tcl/.log.txt   ff std-cell lib + SRAM TT lib, max SPEF, hold sweep
- sweep_body.tcl                   the shared sweep; each wrapper is 8 corner lines
                                   followed by this body
- bounds.txt                       the RESULT lines of the three logs
- sram_lib_dump.py, sram_tt_constraints.txt
                                   the SRAM Liberty tables cited in LIM-01, with the
                                   file sha256, line numbers and index grids
- lib2.py, lib2.txt                standard-cell ss/tt/ff delay ratios and dfxtp_1
                                   constraint shifts, interpolated at one common table
                                   point per arc. An earlier script compared a fixed
                                   table index across libraries whose index grids
                                   differ; its numbers are not used anywhere.

Method
set_timing_derate -cell_delay k on the 11 SRAM instances only. The instance
derate replaces the SDC's 5 percent derate for those cells, so k = 1.05 (late)
and 0.95 (early) reproduce the flow: each log's check_at_baseline equals its
base slack, and restored all_worst equals the flow worst for that corner
(setup +1.446 ns at max_ss, hold +0.089 ns at max_ff).
Setup: k doubles from 1.05 until slack is negative, then 20 bisection steps.
Hold: k = 0 is tried first; if slack stays positive there is no crossing.
Only paths from the SRAMs are swept. Paths into them are bounded by their slack
against the fixed TT setup and hold constraints, since -cell_delay does not
change timing checks.

Limits
The SRAM output slew at ss and pin capacitance changes are not modelled. The
flop comparison in LIM-01 is a scale reference, not a bound.
The exact openroad command line was not recorded; the wrappers use absolute
PDK paths and repo-relative design paths, so they run from the repo root.

lib2.txt inputs: sky130_fd_sc_hd__ss_100C_1v60.lib, sky130_fd_sc_hd__tt_025C_1v80.lib
and sky130_fd_sc_hd__ff_n40C_1v95.lib from the same PDK (volare 0fe599b2), passed
to lib2.py in that order. Re-running lib2.py on them reproduces lib2.txt byte for
byte (checked 2026-09-30).
