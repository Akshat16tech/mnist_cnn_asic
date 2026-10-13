puts "MARK ws"
report_worst_slack -max -digits 4
report_worst_slack -min -digits 4
puts "MARK end"
foreach t {max_slew max_capacitance max_fanout min_pulse_width min_period recovery removal clock_gating_setup clock_gating_hold max_skew} {
  puts "MARK viol $t"
  if {[catch {report_check_types -$t -violators -no_line_splits -digits 4} e]} { puts "REPORT_ERR $e" }
  puts "MARK end"
  puts "MARK worst $t"
  if {[catch {report_check_types -$t -no_line_splits -digits 4} e]} { puts "REPORT_ERR $e" }
  puts "MARK end"
}
puts "MARK setup"
if {[catch {check_setup -verbose -no_input_delay -no_output_delay -multiple_clock -no_clock -unconstrained_endpoints -loops -generated_clocks} e]} { puts "REPORT_ERR $e" }
puts "MARK end"
puts "MARK ann"
if {[catch {report_parasitic_annotation -report_unannotated} e]} { puts "REPORT_ERR $e" }
puts "MARK end"
if {[info exists ::env(S1577_PDN)]} {
  foreach n {VDD VSS} {
    puts "MARK pdn $n"
    if {[catch {check_power_grid -net $n} e]} { puts "REPORT_ERR $e" }
    puts "MARK end"
  }
}
