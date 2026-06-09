# CDC and Lint Report — mnist_cnn_top

## Clock Domain Analysis
Single clock domain design. One clock: clk (100 MHz, SKY130HD). No CDC crossings exist by design.

## Asynchronous Reset Handling
External rst input is asynchronous. A 2-FF synchronizer (rst_sync.v) synchronizes the reset deassertion to the clock domain. The synchronizer first FF output has a false path exception in the SDC to prevent hold analysis on the metastable node.

## Verilator Lint Result
Command: verilator --lint-only -Wall rtl/**/*.v
Result: 0 errors, 0 warnings (after adding lint_off pragmas for intentional unused signals).
Lint report: docs/lint_report.txt

## Known Suppressed Warnings
- MULTITOP on rst_sync.v: module has no parent in lint-only mode, suppressed at file scope
- UNUSEDSIGNAL on cur_base_1/2/3 in conv_engine.v: placeholder registers for future multi-base addressing
- UNUSEDSIGNAL on clk in weight_rom.v: port retained for interface compatibility
- SYNCASYNCNET in mnist_cnn_top.v: intentional async reset with synchronizer
