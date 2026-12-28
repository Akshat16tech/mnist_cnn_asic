# Reset at 279 points of the clock period, on the RTL

rst was asserted and released on the RTL (tree in rtl_tree.txt) in 279 trials, and after each of them the checked control registers were clear. With rst_synced forced to 0 in the same bench all 279 trials report an error, so the check can fail.

The trials combine 31 start times, 0.5 ns apart in the 15.5 ns period, 3 pulse widths (1.0, 7.3 and 40.7 ns) and 3 kinds of traffic: pixel writes, weight words after a start, and the same 3,000 clocks later. RTL simulation has no metastability. As a stand-in, 12 control registers get random values 0.1 ns after the first clock edge that follows the assertion of rst. The clock edges before rst_synced falls have to clear all of them.

## A start in ST_DONE

The state ST_DONE lasts four clocks. A start in any of them is lost, and one in the next clock is taken. The state is entered by a deposit. The planted fault does not reach this part, so it has no failing run.

## Limits

- Each trial has one draw of random values.
- RTL has no timing, so recovery and removal are not covered. reset_sweep_s2b_2026-12-25 has 23 release times on the netlist with SDF.

tb_reset.v is the bench, run in Icarus 11.0; -DCANARY sets the fault. clean.log and canary.log are the two runs.
