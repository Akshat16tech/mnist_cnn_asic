A=$HOME/scratch/a4_arc
ulimit -v 3000000
t0=$(date +%s); s=$(date '+%F %T')
timeout 6h env OMP_NUM_THREADS=1 ngspice -b -o "$A/arc_tt.log" "$A/arc_tt.sp"
rc=$?; t1=$(date +%s)
echo "$s,$(date '+%F %T'),$((t1 - t0)),$rc" >> "$A/result.csv"
