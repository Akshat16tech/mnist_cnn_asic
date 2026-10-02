cd /home/ak_4682/mnist_cnn_asic
set -a; . pnr/openlane/rc_calibration.env; set +a
[ -f /home/ak_4682/scratch/drt_iter0/result_ol.csv ] || echo "start,end,elapsed_s,rc" > /home/ak_4682/scratch/drt_iter0/result_ol.csv
t0=$(date +%s); s=$(date '+%F %T')
bash scripts/run_flow.sh drt_iter0_so_ef854d9_2026-10-02 --only OpenROAD.DetailedRouting --with-initial-state /home/ak_4682/mnist_cnn_asic/pnr/openlane/runs/so_ef854d9/45-openroad-detailedrouting/state_in.json -c DRT_OPT_ITERS=1 > /home/ak_4682/scratch/drt_iter0/drt0b.out 2>&1
rc=$?; t1=$(date +%s)
echo "$s,$(date '+%F %T'),$((t1 - t0)),$rc" >> /home/ak_4682/scratch/drt_iter0/result_ol.csv
