# Gate-level simulation

The routed netlist was simulated with the delays of the final layout. At the slow corner it gives the digit of the INT8 model on 500 of 500 images, with no X read by the host and no violation of the standard-cell checks or of the SRAM setup and hold checks ([gls_sdf_500_max_ss_s2b_2026-12](../evidence/gls_sdf_500_max_ss_s2b_2026-12), commit 431aebb).

![The digit the netlist returned for each of the 500 images](../figures/11_gate_level_sim/01_fig_gls500_grid_s2b.png)

## Runs

| Delays | Corner | Images | Result | Checks applied |
|---|---|---|---|---|
| unit delay | none | 500 | 500 match | none, function alone ([gls_ud_500_s2b_2026-11-26](../evidence/gls_ud_500_s2b_2026-11-26)) |
| SDF | max_ss | 500 | 500 match, 0 violations | cells, SRAM setup and hold ([gls_sdf_500_max_ss_s2b_2026-12](../evidence/gls_sdf_500_max_ss_s2b_2026-12)) |
| SDF | min_ff | 500 | 500 match, image 180 in interpreted mode, 0 violations | cells ([gls_sdf_500_s2b_2026-12-04](../evidence/gls_sdf_500_s2b_2026-12-04), [gls_sdf_img180_interp_s2b_2026-12-21](../evidence/gls_sdf_img180_interp_s2b_2026-12-21)) |
| SDF | both | 20 at each | 40 of 40 match | cells, SRAM and reset ([gls_sdf_sram_sample_s2b_2026-12-05](../evidence/gls_sdf_sram_sample_s2b_2026-12-05)) |
| SDF | min_ff | 4 | 4 match, 0 violations | cells, SRAM setup and hold, with the SRAM read delay ([gls_sdf_minff_delay_s2b_2026-12-27](../evidence/gls_sdf_minff_delay_s2b_2026-12-27)) |

The INT8 model itself reads 3 of these 500 images wrong, 340, 449 and 460, and the netlist repeats its answer there. The simulated netlist is the final one with 22 names changed for the simulator ([gls_inputs_s2b_2026-12-25](../evidence/gls_inputs_s2b_2026-12-25)).

## The SRAM delay that was not applied

An earlier set of 500 images also matched. Reading the simulator's warnings later showed that the SRAM model of that set did not take the read delay from the SDF. It read at the 3 ns fixed in the model, which is inside the 3.55 ns at which image 0 still matches ([gls_sram_model_delay_s2b_2026-12-27](../evidence/gls_sram_model_delay_s2b_2026-12-27)). The model was changed (commit 483523b) and the 500 images were run again. The result above is from the second set.

The delay is the typical 0.394 ns, as the flow writes it, and not the 0.760 ns scaled to the slow corner. To see whether that matters, the delay was raised on image 0 until it broke. The digit is still right at 3.55 ns and wrong at 4.73 ns, so the slow value is far inside the working range ([gls_sram_read_delay_2026-12-21](../evidence/gls_sram_read_delay_2026-12-21)).

## A right digit is not enough

With one planted SRAM fault the simulator reported 48,124 violations, and the digit still came out right. The pass rule is therefore a matching digit and 0 violations ([gls_checks_rerun_s2b_2026-12](../evidence/gls_checks_rerun_s2b_2026-12)). A 12 ns clock, too fast for the layout, gives 71,046 violations ([gls_sdf_s2b_2026-11-03](../evidence/gls_sdf_s2b_2026-11-03)).

## Four reports on the reset

With the reset checks on, every min_ff run prints 4 violations at the two reset flops. The delay file gives these limits as negative numbers, and the simulator applied them as positive ones: -0.088 ns became +88 ps. The reports are artifacts, and the simulator cannot check the reset release either way. W-GLS-RST in [WAIVERS.md](../WAIVERS.md) has the analysis. The release is covered by the two-flop synchronizer and by timing analysis behind it ([08_timing.md](08_timing.md#reset)).

## One flop needs a push

The flop `_29394_` starts unknown, and its own output feeds its input, so in simulation it never becomes known. The testbench holds it at 0 for five clocks during reset. Without that, all 31 images tried read X ([gls_sdf_50img_s2b_2026-11-23](../evidence/gls_sdf_50img_s2b_2026-11-23)). A real flop starts at 0 or 1, and image 0 gives the right digit from either value ([gls_checks_rerun_s2b_2026-12](../evidence/gls_checks_rerun_s2b_2026-12)). A reset path that clears it in simulation too is an RTL change for the next revision.

## Limits

- Timing simulation covers 500 of the 10,000 test images, at max_ss and at min_ff. The RTL covers all 10,000.
- The min_ff set ran before the model change, without SRAM checks and without the SRAM read delay of the SDF. Compiled, it matches on 499 images ([gls_sdf_500_s2b_2026-12-04](../evidence/gls_sdf_500_s2b_2026-12-04)). On image 180 the simulator itself crashes, in its own delay code ([gls_cvc_crash_img180_2026-11-29](../evidence/gls_cvc_crash_img180_2026-11-29)). In interpreted mode that image matches.
- 488 flops still read X at the end of every run, and none of them is an entry the RTL declares. 472 are spare array entries that synthesis built. The other 16 are the SRAM read-data capture flops, _29770_ to _29785_ ([IMPLEMENTATION.md](../IMPLEMENTATION.md)).
