proc hold {tag} {
  puts "RWS $tag min"; report_worst_slack -min -digits 4
  foreach {dir plist} [list in [all_inputs -no_clocks] out [all_outputs]] {
    foreach p $plist {
      if {$dir eq "in"} { set e [find_timing_paths -path_delay min -from $p -group_count 1 -endpoint_count 1 -sort_by_slack]
      } else { set e [find_timing_paths -path_delay min -to $p -group_count 1 -endpoint_count 1 -sort_by_slack] }
      if {[llength $e] > 0} { puts "PORT $tag $dir min [get_full_name $p] [format %.4f [get_property [lindex $e 0] slack]]" } else { puts "PORT $tag $dir min [get_full_name $p] none" }
    }
  }
  puts "RWS $tag min again"; report_worst_slack -min -digits 4
}
