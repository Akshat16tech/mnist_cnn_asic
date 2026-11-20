set -u
O=$HOME/s_a06; R=pnr/openlane/runs/p119_final_t1550_s2b; H=docs/evidence/io_budget_host_s2b_2026-11-17/sdc; E=docs/evidence/sta_est_9corner_s2b_2026-10-30/est_v3b
P=$(dirname $(find ~/OpenLane/pdks/volare -path '*0fe599b2*' -name 'sky130_fd_sc_hd__ff_n40C_1v95.lib' | head -1))
for f in $H/*.sdc; do c=$(basename $f .sdc); x=${c%%_*}; l=${c#*_}
  SL=$(sed -n 2p $E/$c.tcl | sed 's/^read_liberty {\(.*\)}$/\1/')
  s=$O/sdc/$c.sdc; cp $f $s
  cat >> $s <<'ADD'
# A06 what-if additions: guard the vclk_host input port list; state the flow max capacitance (pF)
proc a06_nonempty {coll name} { set n [llength $coll]; if {$n == 0} { error "A06: $name binds to 0 objects" }; puts "A06 guard $name $n" }
a06_nonempty [get_ports {s_awaddr[*] s_awvalid s_wdata[*] s_wvalid s_bready s_araddr[*] s_arvalid s_rready}] "vclk_host input ports"
set_max_capacitance 0.2 [current_design]
ADD
  env STDLIB=$P/sky130_fd_sc_hd__$l.lib SRAMLIB=$SL ODB=$R/09-odb-cellfrequencytables/mnist_cnn_top.odb SPEF=$R/10-openroad-rcx/$x/mnist_cnn_top.$x.spef SDC=$s \
    openroad -no_init -no_splash $O/a06.tcl < /dev/null > $O/sta/$c.log 2>&1
  echo "$c rc $? $(grep -o 'A06 guard.*' $O/sta/$c.log) setup $(grep 'worst slack' $O/sta/$c.log | sed -n 1p | awk '{print $NF}') hold $(grep 'worst slack' $O/sta/$c.log | sed -n 2p | awk '{print $NF}') cap_over_0.2 $(awk '/BEGIN cap/{f=1;next}/END cap/{f=0}f' $O/sta/$c.log | grep -c VIOLATED)"
done
