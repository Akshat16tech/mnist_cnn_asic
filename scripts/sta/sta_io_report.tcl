# sta_io_report.tcl -- I/O timing margins that OpenLane's built-in STA never reports.
#
# WHY THIS EXISTS
# OpenLane's per-corner STA script is vendored inside the installed package
# (openlane/scripts/openroad/sta/corner.tcl) and exposes no config hook for extra
# reporting. Its max.rpt/min.rpt are `report_checks -group_count 1000` over ALL
# endpoints; in this design the worst 1000 of both are entirely flip-flop
# endpoints, so output-port margins never appear. They are therefore *unmeasured*,
# not clean -- see docs/journal/DEBUG_JOURNAL.md D-012.
#
# Editing the vendored corner.tcl would put a signoff input outside the repo
# (which scripts/checks/check_sources.sh exists to prevent) and would be lost on any
# OpenLane reinstall. This runs standalone against a finished run instead.
#
# HOW IT WORKS
# Rather than reimplementing the corner setup, this sources the run's own
# per-corner _env_*.tcl -- the exact environment that corner.tcl saw -- and then
# OpenLane's own common/io.tcl loader. So the netlist, liberty, SPEF and SDC are
# guaranteed identical to what signoff used. Only the reporting differs.
#
# USAGE
#   ./scripts/sta/sta_io_report.sh <run-tag> [corner]

if { ![info exists ::env(RUN_DIR)] || ![info exists ::env(CORNER)] } {
    puts "ERROR: RUN_DIR and CORNER must be set (use scripts/sta/sta_io_report.sh)"
    exit 1
}

set run_dir $::env(RUN_DIR)
set corner  $::env(CORNER)

# The STA step directory for this run (e.g. 55-openroad-stapostpnr).
set sta_dirs [glob -nocomplain -directory $run_dir *stapostpnr*]
if { [llength $sta_dirs] == 0 } {
    puts "ERROR: no *stapostpnr* step under $run_dir -- did the run reach signoff STA?"
    exit 1
}
set sta_dir [lindex [lsort $sta_dirs] end]

set corner_dir $sta_dir/$corner
if { ![file isdirectory $corner_dir] } {
    puts "ERROR: no corner directory $corner_dir"
    puts "       available: [glob -tails -directory $sta_dir -nocomplain *_*]"
    exit 1
}

# Replay the exact environment corner.tcl ran under.
set env_files [glob -nocomplain -directory $corner_dir _env_*.tcl]
if { [llength $env_files] == 0 } {
    puts "ERROR: no _env_*.tcl in $corner_dir"
    exit 1
}
# io.tcl sources $::env(_TCL_ENV_IN) itself, so point it at this corner's env file
# and let OpenLane's own loader do the work.
set ::env(_TCL_ENV_IN) [lindex [lsort $env_files] 0]

set_cmd_units -time ns -capacitance pF -current mA -voltage V \
    -resistance kOhm -distance um
set sta_report_default_digits 6

# OpenLane's own loader: read_timing_info / read_spefs. Reusing it means the
# design state here cannot drift from what signoff analyzed.
source $::env(SCRIPTS_DIR)/openroad/common/io.tcl

# read_timing_info/read_spefs expect three per-corner variables that the OpenLane
# Python step injects and _env_*.tcl does not carry. Rebuild them by matching the
# corner name against the pattern->path maps the env file *does* provide, which is
# the same selection OpenLane itself performs.
proc select_for_corner {map corner} {
    set out {}
    foreach {pattern path} $map {
        if { [string match $pattern $corner] } { lappend out $path }
    }
    return $out
}

set ::env(_CURRENT_CORNER_NAME) $corner

set ::env(_CURRENT_CORNER_LIBS) [select_for_corner $::env(LIB) $corner]
if { [llength $::env(_CURRENT_CORNER_LIBS)] == 0 } {
    puts "ERROR: no liberty in \$LIB matches corner '$corner'"
    exit 1
}

set ::env(_CURRENT_CORNER_NETLISTS) [list $::env(CURRENT_NETLIST)]

# Top-level parasitics go in _CURRENT_SPEF_BY_CORNER (a single path).
# _CURRENT_CORNER_SPEFS is a different structure -- instance-path sub-SPEFs -- and
# setting it here instead silently leaves the design with no parasitics at all.
if { [info exists ::env(CURRENT_SPEF)] } {
    set spefs [select_for_corner $::env(CURRENT_SPEF) $corner]
    if { [llength $spefs] == 0 } {
        puts "ERROR: no SPEF in \$CURRENT_SPEF matches corner '$corner'"
        exit 1
    }
    set ::env(_CURRENT_SPEF_BY_CORNER) [lindex $spefs 0]
}

# The SDC the run itself consumed, resolved from state_in.json by the wrapper.
set ::env(_SDC_IN) $::env(SDC_FILE)

read_timing_info
read_spefs

set c [lindex [sta::corners] 0]
sta::set_cmd_corner $c

proc banner {title} {
    puts "\n==========================================================================="
    puts " $title"
    puts "==========================================================================="
}

banner "OUTPUT PORT SETUP (max) -- corner $corner"
report_checks -to [all_outputs] -path_delay max -sort_by_slack \
    -group_count 50 -fields {slew cap input nets fanout} \
    -format full_clock_expanded -corner [$c name]

banner "OUTPUT PORT HOLD (min) -- corner $corner"
report_checks -to [all_outputs] -path_delay min -sort_by_slack \
    -group_count 50 -fields {slew cap input nets fanout} \
    -format full_clock_expanded -corner [$c name]

banner "INPUT PORT HOLD (min) -- corner $corner"
report_checks -from [all_inputs] -path_delay min -sort_by_slack \
    -group_count 50 -fields {slew cap input nets fanout} \
    -format full_clock_expanded -corner [$c name]

banner "SUMMARY -- corner $corner"
puts "worst slack (max/setup, all endpoints) : [sta::worst_slack -max]"
puts "worst slack (min/hold,  all endpoints) : [sta::worst_slack -min]"
