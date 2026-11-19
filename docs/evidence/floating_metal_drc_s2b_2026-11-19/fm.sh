set -u
cd /home/ak_4682/s332_fm_2026-11-19
for p in openroad magic klayout yosys; do if pgrep -x $p > /dev/null; then echo "STOP $p running"; exit 1; fi; done
/usr/bin/time -v prlimit --as=4000000000 klayout -b -zz -r /home/ak_4682/OpenLane/pdks/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af/sky130A/libs.tech/klayout/drc/sky130A_mr.drc -rd input=/home/ak_4682/mnist_cnn_asic/pnr/openlane/runs/p119_final_t1550_s2b/13-magic-streamout/mnist_cnn_top.gds -rd topcell=mnist_cnn_top -rd report=/home/ak_4682/s332_fm_2026-11-19/drc_fm.xml -rd feol=true -rd beol=true -rd floating_metal=true -rd offgrid=true -rd seal=true -rd threads=4 -rd floating_met=true > fm.log 2>&1; echo "drc rc=$? $(date +%T)"
echo "items $(grep -c '<item>' drc_fm.xml)"; grep -o '<category>[^<]*' drc_fm.xml | sort | uniq -c | sort -rn | head -12; grep 'Maximum resident' fm.log; echo DONE
