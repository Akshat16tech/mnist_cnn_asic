cd ~/mnist_cnn_asic || exit 1
for c in 40 60; do
  T=p87_19ns_ring_c$c
  if [ -e pnr/openlane/runs/$T ]; then echo "$(date +%F_%T) $T SKIP run dir exists" >> ~/runlogs/p87ring_done.txt; continue; fi
  RUN_FLOW_CONFIG=$PWD/pnr/openlane/config_ring_c$c.json bash scripts/run_flow.sh $T > ~/runlogs/$T.out 2>&1
  rc=$?
  echo "$(date +%F_%T) $T rc $rc" >> ~/runlogs/p87ring_done.txt
done
