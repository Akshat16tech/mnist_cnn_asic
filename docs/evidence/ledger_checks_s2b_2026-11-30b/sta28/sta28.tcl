set PDK $::env(PDKL); set R $::env(RUN)/final
read_liberty $PDK/sky130_fd_sc_hd/lib/sky130_fd_sc_hd__$::env(LIBC).lib
read_liberty $PDK/sky130_sram_macros/lib/sky130_sram_1kbyte_1rw1r_8x1024_8_TT_1p8V_25C.lib
read_verilog $R/nl/mnist_cnn_top.nl.v
link_design mnist_cnn_top
read_spef $R/spef/max/mnist_cnn_top.max.spef
read_sdc $::env(SDC)
puts "TAG $::env(TAG)"
puts "== WORST"; report_worst_slack -max -digits 4; report_worst_slack -min -digits 4; report_tns -digits 4
if {$::env(FULL) == 1} {
  puts "== T3 disabled edges"; report_disabled_edges
  puts "== T5 T6 pulse width and min period violators"; report_check_types -min_pulse_width -min_period -violators
  puts "== T16 path groups"; if {[catch {puts [sta::path_group_names]} e]} { puts "path_group_names not available: $e" }
  puts "== K5 clock skew"; if {[catch {report_clock_skew -setup -digits 4} e]} { puts "skew setup: $e" }; if {[catch {report_clock_skew -hold -digits 4} e]} { puts "skew hold: $e" }
  puts "== C2 wildcard matches in the SDC"; set fh [open $::env(SDC)]; set n 0
  while {[gets $fh l] >= 0} { incr n
    foreach {m cmd pat} [regexp -all -inline {get_(ports|pins|cells|nets)\s+\{?([^\]\}]*\*[^\]\}]*)\}?} $l] {
      set pat [string trim $pat]; if {[catch {set c [llength [get_$cmd $pat]]} e]} { set c "ERR $e" }; puts "C2 line $n get_$cmd $pat -> $c" } }
  close $fh
}
