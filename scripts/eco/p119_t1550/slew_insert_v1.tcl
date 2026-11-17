# slew_insert_v1.tcl (2026-10-29): ECO_SLEW_TCL wrapper for pass 5 strike 2b. Runs slew_buffers_v3.tcl (ECO_SLEW_REAL) and then
# scripts/eco/insert.tcl (ECO_INSERT; reads ECO_FAIL, ECO_NADDR, ECO_NCLK), the strike-2b pin buffers of p63, and adds the
# inserted count to sfk. antenna_post_route.tcl has no insert hook of its own; this keeps it unchanged.
source $::env(ECO_SLEW_REAL)
source $::env(ECO_INSERT)
set sfk [expr {$sfk + $na + $nc}]
say "slew_insert: sfk $sfk after insert (addr $na clk1 $nc)"
