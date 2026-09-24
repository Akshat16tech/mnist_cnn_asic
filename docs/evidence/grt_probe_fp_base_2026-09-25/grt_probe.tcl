read_db /home/ak_4682/mnist_cnn_asic/pnr/openlane/runs/fp_base_707e3eb/36-openroad-resizertimingpostcts/mnist_cnn_top.odb
set_routing_layers -signal met1-met5 -clock met1-met5
set_global_routing_layer_adjustment li1 0.99
foreach l {met1 met2 met3 met4 met5} { set_global_routing_layer_adjustment $l 0.3 }
global_route -allow_congestion -congestion_iterations 5 -congestion_report_file /tmp/grt_probe_congestion.rpt -verbose
