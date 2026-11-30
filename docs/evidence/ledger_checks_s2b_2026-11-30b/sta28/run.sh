set -u
M=$HOME/s_sta28; export PDKL=/home/ak_4682/OpenLane/pdks/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af/sky130A/libs.ref RUN=$HOME/mnist_cnn_asic/pnr/openlane/runs/p119_final_t1550_s2b
for job in "ss50 ss_100C_1v60 50 1" "ff50 ff_n40C_1v95 50 1" "ss40 ss_100C_1v60 40 0" "ss60 ss_100C_1v60 60 0" "ff40 ff_n40C_1v95 40 0" "ff60 ff_n40C_1v95 60 0"; do
  set -- $job; TAG=$1 LIBC=$2 SDC=$M/sdc_$3.sdc FULL=$4 nice -n 10 sta -no_init -exit $M/sta28.tcl > $M/$1.log 2>&1; echo "$(date '+%F %T') $1 rc $?"
done; echo "sta28 done"
