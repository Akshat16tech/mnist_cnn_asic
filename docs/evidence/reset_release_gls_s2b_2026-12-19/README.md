# Reset release timing in SDF simulation, s2b, min_ff

Image 0, min_ff_n40C_1v95 SDF, 15.5 ns, the gate-level SRAM model v2 and the cell library copy whose dfstp cells carry separate $recovery and $removal checks (lib_checks_dfstp_1.txt). Each run stops at 200 ns; tb_change.diff shows the two bench changes. Inputs are in inputs.sha256.

Run A releases rst as the 50-image bench does, 1.0 ns after a rising edge: 4 violations at 117,435 ps on _29161_ and _29162_, where SET_B and the delayed clock reach the flops 23 ps apart. Run B releases rst 3.0 ns later: 0. Run C is B with recovery and removal set to 8 ns: also 0, although SET_B arrives about 3 ns after the clock edge. In this set-up the removal side is not caught, so these runs cover recovery only; removal stays with STA (W-RSTSYNC).
