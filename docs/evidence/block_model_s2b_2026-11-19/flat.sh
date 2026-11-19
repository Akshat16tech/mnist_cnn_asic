set -u
O=/home/ak_4682/s315_model_2026-11-19; P=/home/ak_4682/mnist_cnn_asic/docs/evidence/path_groups_s2b_2026-11-18
cd $O
[ -e flat.log ] && { echo "STOP flat.log exists"; exit 1; }
for p in openroad magic klayout yosys; do if pgrep -x $p > /dev/null; then echo "STOP $p running"; exit 1; fi; done
sed 's#^exit$#report_checks -from [get_ports {s_araddr[1]}] -path_delay max -format full_clock_expanded -digits 4\nreport_checks -from [get_ports {s_araddr[0]}] -path_delay min -format full_clock_expanded -digits 4\nreport_checks -to [get_ports s_rvalid] -path_delay max -format full_clock_expanded -digits 4\nreport_checks -to [get_ports {s_rdata[2]}] -path_delay min -format full_clock_expanded -digits 4\nexit#' $P/max_ss_100C_1v60.tcl > flat.tcl
[ "$(grep -c '^report_checks' flat.tcl)" = 4 ] || { echo "STOP tcl edit"; exit 1; }
prlimit --as=3000000000 timeout 900 openroad -no_splash -exit flat.tcl < /dev/null > flat.log 2>&1; echo "flat rc=$?"
grep -E 'Startpoint|Endpoint|slack' flat.log
echo DONE
