# SRAM read arc by SPICE on a trimmed macro netlist: negative result, fallback taken

Question: can one read arc of sky130_sram_1kbyte_1rw1r_8x1024_8 (clk0 fall to dout, vendor TT 0.392 ns at 0.0069 pF)
be simulated with ngspice on this laptop in under 1 h and 2 GB, so SS and FF libraries can be characterized?

## Runs
| Run | Netlist | Deck | Result |
|---|---|---|---|
| 2026-10-01 | full macro (9,457 instances) | .tran 5p 45n, two writes then a read | out of memory after 11,887 s (docs/evidence/sram_spice_feasibility_2026-10-01) |
| 2026-10-02 | full macro | .tran 50p 6n | stopped by the 7,200 s timeout before 6 ns (docs/evidence/sram_spice_probe_2026-10-02) |
| 2026-10-05 trimmed | bitcell_array 128 x 64 trimmed to row 0 plus every 8th column (1,080 of 8,192 cells; 2,345 of 9,457 instances) | .tran 50p 6n | rc 1 after 1208 s, peak 2992180 kB (trimmed_run/) |
| 2026-10-05 final | same trimmed netlist | data by initial condition, one read, .tran 50p 12n, only clk0 and dout saved, raw data to disk | run rc 1, wall 1207 s, peak 2992444 kB, measured bits 0 (final_run/) |

## Verdict: FAIL
The exit (one read in under 1 h and 2 GB) was not met within the 10 h, five-round-trip budget. Phase 3 takes its
stated fallback: SRAM SS and FF timing by bounded scaling from the vendor TT library, labelled as such, and the
limitation that SS and FF SRAM timing is not characterized (LIM-01) stays. No further SPICE runs of this macro.

## How the data is set and what is calibrated
- The stored data is set by initial condition (.ic on the cell storage nodes Q and Q_bar of row 0), not written by
  write cycles; write timing is not exercised.
- Only the read arc (clk0 fall to dout) is measured and calibrated; setup, hold and write arcs are not.
- The trimmed netlist keeps the bitline load of the read columns and the wordline load of the read row; the removed
  cells load other rows and columns. inputs.sha256 names the PDK netlist the trim was made from.
