# SRAM half-cycle read: slack before and after the adopted floorplan (2026-10-06)

Question: how much margin does the SRAM half-cycle read have, before and after the adopted floorplan, and does it need a deliberate SRAM clock-pin latency (useful skew) to reach the next period target of about 19 ns?

Answer: no deliberate skew is needed at 19 ns. At max_ss the SRAM-launched half-cycle read keeps +0.955 ns at 19 ns with the SS SRAM estimate (floor 17.090 ns) and +1.368 ns with the vendor TT SRAM Liberty (floor 16.264 ns). Revisit if a period target of 17.1 ns or less is chosen (D-065).

## Why the path is half-cycle

The SRAM reads on the falling clock edge (rtl/sram_models, negedge clk0/clk1; the Liberty launches dout on the clock fall), and the capturing flops sample on the rising edge, so the read gets half the period. A half-cycle path gains 0.5 ns of slack per ns of period, so its period floor is T minus twice its slack.

## Before and after (halfcycle_table.txt)

| corner | before: signoff slack / floor | after: adopted floorplan slack / floor | after: slack at 19 ns |
|---|---|---|---|
| max_ss_100C_1v60 | 6.473 / 17.055 | 6.868 / 16.264 | +1.368 (TT SRAM), +0.955 (SS estimate) |

All 9 corners are in halfcycle_table.txt. At the TT and FF corners the half-cycle read is the worst setup path of the design at 30 ns, as it was at signoff; at the SS corners the worst setup is a same-edge logic path (max_ss +2.263 ns).

The SS estimate applies the signoff difference between the SS-estimate and TT SRAM libraries (setup from SRAM +6.060 against +6.473 ns, D-059) to the adopted value; it is an estimate, not a run with the SS libraries.

## Clock latency and room (max_ss, halfcycle_table.txt)

Clock tree synthesis already gives every SRAM its clock earlier than the flops that capture its data: 0.026 to 0.555 ns at max_ss (binding macro u_feat_buf.g_sram[4]: 2.859 ns at clk1 against 3.021 ns at the capture flops). Advancing an SRAM clock by d moves its read setup by +d and the period floor by -2d, and costs d of setup into the SRAM and of hold on SRAM-launched paths. Over 9 corners those allow up to 14.671 ns of advance (max_ss); delaying an SRAM clock is limited to 0.192 ns by hold into the SRAM at min_ff. The practical limit on advance is the clock tree (the SRAM pins sit near the end of the tree), not timing.

## Method

OpenSTA in OpenROAD on the p4trial_r2 post-route database (odb and RCX SPEF from step 56), the same Liberty and SDC reads as docs/evidence/clock_period_eco2_2026-09-30, propagated clocks; for each SRAM: report_checks from clk0 and clk1 (setup and hold) and to its address, data, chip-select and write-enable pins (setup and hold); plus the worst fall-to-rise path and the worst setup path. sta/ holds the scripts, logs and sram_clock_checks.csv (612 reports). Port 0 is the write port; its read output has no load, so the 22 reports per corner from clk0 print "No paths found."; the worst setup per corner equals the flow's own STA (max_ss +2.263 ns).

## Limits

The SRAM uses the vendor TT Liberty at every corner (as in the flow); SS and FF SRAM behaviour is the D-059 estimate. Measured on the current RTL; the next RTL revision is measured again at its first full run.
