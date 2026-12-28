# SRAM read delay in gate-level simulation

Image 0 gives the right digit at max_ss with an SRAM read delay of 0.394, 2.36 and 3.55 ns. At 4.73 ns the digit is X, with 232 violations. The signoff SDF has 0.394 ns.

Before 483523b the SRAM model ignored the delay of the SDF. The rows k6 to k46 of result_rows.csv come from that model and match at every factor, so they do not test the delay. The rows fx1, fxk6, fxk9 and fxk12 come from the corrected model. tb.v with t5.sdf and t18.sdf is the bench that shows the difference: r5.log and r18.log are before the change, f5.log and f18.log after it. All runs are OSS-CVC 7.00b at 15.5 ns.
