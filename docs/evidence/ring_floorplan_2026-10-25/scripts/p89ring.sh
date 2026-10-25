cd ~/mnist_cnn_asic || exit 1
for v in c40 c40_h10; do
  T=p89_19ns_ring_${v/_/}
  if [ -e pnr/openlane/runs/$T ]; then echo "$(date +%F_%T) $T SKIP run dir exists" >> ~/runlogs/p89ring_done.txt; continue; fi
  RUN_FLOW_CONFIG=$PWD/pnr/openlane/config_ring_$v.json bash scripts/run_flow.sh $T > ~/runlogs/$T.out 2>&1
  rc=$?
  echo "$(date +%F_%T) $T rc $rc" >> ~/runlogs/p89ring_done.txt
done
