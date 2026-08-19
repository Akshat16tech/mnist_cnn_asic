#!/bin/bash
# Wait for the sweep, then run one-hot at 30ns / 1500um / 45% —
# identical physical config to baseline_v3b so the ONLY variable is encoding.
while pgrep -f "run_sweep.sh" > /dev/null; do sleep 60; done
echo "sweep done, starting one-hot"
cd /tmp/onehot
mkdir -p pnr/openlane
cp /tmp/config_v3b.json pnr/openlane/config.json
cp -r /home/ak_4682/mnist_cnn_asic/pnr/openlane/macro_views_v2 pnr/openlane/
cp -r /home/ak_4682/mnist_cnn_asic/pnr/openlane/macro_gds_v2 pnr/openlane/
cp /home/ak_4682/mnist_cnn_asic/pnr/openlane/macro_placement_v2.cfg pnr/openlane/
cp /home/ak_4682/mnist_cnn_asic/pnr/openlane/custom_pdn_cfg.tcl pnr/openlane/
cp /home/ak_4682/mnist_cnn_asic/syn/constraints.sdc syn/
python3 - <<'PY'
import json
c=json.load(open('pnr/openlane/config.json'))
c["CLOCK_PERIOD"]=30.0
c["DIE_AREA"]="0 0 1500 1500"; c["CORE_AREA"]="10 10 1490 1490"
c["PL_TARGET_DENSITY_PCT"]=45
c["VERILOG_FILES"]=[f.replace("/home/ak_4682/mnist_cnn_asic","/tmp/onehot") for f in c["VERILOG_FILES"]]
for k in ("EXTRA_LEFS","EXTRA_GDS_FILES"):
    c[k]=[f.replace("/home/ak_4682/mnist_cnn_asic","/tmp/onehot") for f in c[k]]
for k in ("MACRO_PLACEMENT_CFG","FP_PDN_CFG","PNR_SDC_FILE","SIGNOFF_SDC_FILE"):
    if isinstance(c.get(k),str): c[k]=c[k].replace("/home/ak_4682/mnist_cnn_asic","/tmp/onehot")
json.dump(c,open('pnr/openlane/config.json','w'),indent=4)
PY
sed -i "s/^create_clock .*/create_clock -name clk -period 30 [get_ports clk]/" syn/constraints.sdc
cd pnr/openlane && python3 -m openlane ./config.json --design-dir . --run-tag onehot_30ns \
  > /home/ak_4682/mnist_cnn_asic/logs/run_onehot_30ns.log 2>&1
echo "one-hot done"
