# Block timing model at max_ff against the flat s2b block

block_model_s2b_2026-11-19 checked the block Liberty at max_ss only. This folder repeats four port checks at max_ff_n40C_1v95. ff.tcl times the flat s2b database: final odb, max SPEF, the ff_n40C_1v95 cell library, the FF SRAM estimate library, the SDC of record and propagated clocks. ffnd.tcl is the same with set_timing_derate early and late at 1.0. mff.tcl times wrap.v, the block as one cell with final/lib/max_ff_n40C_1v95/mnist_cnn_top__max_ff_n40C_1v95.lib, under the same SDC. ff.sh runs the three in turn; the logs are ff.log, ffnd.log and mff.log.

| check | flat | flat, derate 1.0 | model | model minus flat | model minus flat, derate 1.0 |
|---|---|---|---|---|---|
| s_araddr[1] input setup | 4.4578 | 4.6425 | 4.6253 | +0.1675 | -0.0172 |
| s_araddr[0] input hold | 0.4072 | 0.5194 | 0.5256 | +0.1184 | +0.0062 |
| s_rvalid output setup | 6.9409 | 7.0390 | 6.8634 | -0.0775 | -0.1756 |
| s_rdata[2] output hold | 1.3459 | 1.4299 | 1.3891 | +0.0432 | -0.0408 |

Slacks in ns. Against the derated flat block the model is 0.1675 ns optimistic on input setup and 0.1184 ns on input hold. Against the flat block with derate 1.0 the two input checks agree within 0.0172 ns, and the model is 0.1756 ns pessimistic on s_rvalid setup and 0.0408 ns on s_rdata[2] hold. That the model carries no derate is inferred from the closer match at 1.0; the Liberty file was not read for it.

The flat runs peaked at 435,308 and 418,620 kB and took 31.90 and 16.80 s; the model run peaked at 123,540 kB and took 0.50 s.
