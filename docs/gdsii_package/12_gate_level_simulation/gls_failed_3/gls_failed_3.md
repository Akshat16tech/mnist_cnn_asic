# Gate-level simulation, failed 3: "zero delay" was the wrong name for the gate-level cell models, 2026-10-02

Entry:    unit-delay cell models called zero delay (docs/journal/DEBUG_JOURNAL.md), classed minor failure / method error
Date:     2026-10-02
Record:   docs/journal/DEBUG_JOURNAL.md, entry D-045, quoted below (other entries named in [brackets])
Final:    gls_passed

## Result
Symptom: the gate-level evidence called the runs zero delay. tb/test_top/Makefile.gls compiles the cell models with -DFUNCTIONAL -DUNIT_DELAY=#1.

## Cause
In sky130_fd_sc_hd.v (open_pdks 0fe599b2) UNIT_DELAY appears 116 times, all on sequential primitives (90 udp_dff, 26 udp_dlatch), timescale 1 ns. So combinational cells switch at zero delay and flip-flop and latch outputs change 1 ns after their edge, against a 10 ns testbench clock, with no SDF.

## Change
The results stand: 48 of 48 images equal to RTL. A real-delay (SDF) gate-level run is still to do.

## Full entry from the record

Symptom: the gate-level evidence called the runs zero delay. tb/test_top/Makefile.gls compiles the cell models with -DFUNCTIONAL -DUNIT_DELAY=#1. In sky130_fd_sc_hd.v (open_pdks 0fe599b2) UNIT_DELAY appears 116 times, all on sequential primitives (90 udp_dff, 26 udp_dlatch), timescale 1 ns. So combinational cells switch at zero delay and flip-flop and latch outputs change 1 ns after their edge, against a 10 ns testbench clock, with no SDF. The results stand: 48 of 48 images equal to RTL. A real-delay (SDF) gate-level run is still to do. Evidence: docs/evidence/gls_cell_models_2026-10-02 (e57fd62).

## Files

tool.png   real lines from the evidence files the entry cites, with line numbers
plot.svg   not drawn: the record gives no before and after pair to plot

## Source

| file | taken from | sha256 |
|---|---|---|
| record entry text | repo at 3a3fd70: docs/journal/DEBUG_JOURNAL.md | bbd1d4ce2b41395d |
| README.md | repo at 3a3fd70: docs/evidence/gls_cell_models_2026-10-02/README.md | f45beb32d4b248f1 |
| unit_delay_lines.txt | repo at 3a3fd70: docs/evidence/gls_cell_models_2026-10-02/unit_delay_lines.txt | cf8cf89843624948 |
