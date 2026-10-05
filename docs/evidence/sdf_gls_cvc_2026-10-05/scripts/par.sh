# min_ff (hold) and the SDF canary (max_ss at 25 ns, below the 28.55 ns minimum period) in parallel
cd "$(dirname "$0")"
bash run_gls3.sh sdf:min_ff_n40C_1v95 & bash run_gls3.sh sdf:max_ss_100C_1v60@25 & wait
