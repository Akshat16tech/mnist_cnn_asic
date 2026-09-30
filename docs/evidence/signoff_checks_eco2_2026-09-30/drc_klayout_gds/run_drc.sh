#!/bin/bash
echo "start $(date +%T)" > "/home/ak_4682/scratch/drc_klayout_gds_705/times.txt"
klayout -b -zz -r "/home/ak_4682/OpenLane/pdks/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af/sky130A/libs.tech/klayout/drc/sky130A_mr.drc" -rd input="/home/ak_4682/mnist_cnn_asic/pnr/openlane/runs/so_ef854d9_eco2/final/klayout_gds/mnist_cnn_top.klayout.gds" -rd topcell=mnist_cnn_top -rd report="/home/ak_4682/scratch/drc_klayout_gds_705/drc_violations.klayout.xml" -rd feol=true -rd beol=true -rd floating_metal=false -rd offgrid=true -rd seal=true -rd threads=4 > "/home/ak_4682/scratch/drc_klayout_gds_705/drc.log" 2>&1
echo "rc=$? end $(date +%T)" >> "/home/ak_4682/scratch/drc_klayout_gds_705/times.txt"
