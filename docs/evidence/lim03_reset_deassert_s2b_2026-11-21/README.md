# Reset deassert timing on s2b (LIM-03)

LIM-03 bounds the reset tree by timing the synchronous deassert paths from the two reset synchroniser flops, _29161_ and _29162_ (reset_synchroniser_s2b_2026-11-17). Two standalone OpenROAD runs on the s2b final odb with the SDC of record and propagated clocks: max_ss.tcl reads the ss_100C_1v60 cell library, the SS SRAM estimate library and the max SPEF; min_ff.tcl reads the ff_n40C_1v95 cell library, the FF SRAM estimate library and the min SPEF. Each reports the worst path from the two flops.

| check | corner | slack (ns) | path |
|---|---|---|---|
| setup | max_ss_100C_1v60 | +2.4644 | _29162_ to _29737_ |
| hold | min_ff_n40C_1v95 | +0.2651 | _29162_ to _29257_ |

gate/ repeats the same reads with report_worst_slack: 0.7534 at max_ss and 0.0649 at min_ff. These equal the max_ss setup and the min_ff hold in sta_est_9corner_s2b_2026-10-30, so the two scripts read the same inputs as the record.
