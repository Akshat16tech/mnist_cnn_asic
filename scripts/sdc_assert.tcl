# sdc_assert.tcl - fail the flow if an SDC exception binds to nothing.
#
# Three of four SDC exceptions in this design matched zero objects and
# warned at every OpenROAD invocation for the entire run:
#   [STA-0361] net 'u_rst_sync/sync_ff[0]' not found
#   [STA-0472] no valid objects specified for -through
#   [STA-0471] no valid objects specified for -from    (x2, both MCPs)
#   [STA-0473] no valid objects specified for -to      (x2, both MCPs)
#
# Cause: SYNTH_HIERARCHY_MODE=flatten + SYNTH_AUTONAME=false destroy the
# hierarchical names the collections were written against.

proc assert_nonempty {coll name} {
    set n [llength $coll]
    if {$n == 0} {
        error "SDC FAIL: '$name' matched 0 objects - constraint has no effect"
    }
    puts "SDC OK: '$name' matched $n objects"
}
