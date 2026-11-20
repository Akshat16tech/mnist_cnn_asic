# Test-mode SDC sketch (shift and capture)

The netlist of record has no scan logic: DFT is RTL item X13, outside this revision. These two files show how the constraints would be split once scan exists, and are not read by any flow or STA script here.

test_shift.sdc: test_mode 1 and scan_en 1 by case analysis, an assumed 50 ns tester clock on clk, scan_in and scan_out delays, functional host ports false-pathed, the same drive, transition and load as the functional SDC. Hold on the chain is the check of interest (lockup latches between clock-tree branches).

test_capture.sdc: test_mode 1 and scan_en 0, the functional 15.5 ns clock for at-speed capture (50 ns for stuck-at, commented), primary inputs and outputs false-pathed.

Port names test_mode, scan_en, scan_in and scan_out are placeholders; the AXI port names match the current top level.
