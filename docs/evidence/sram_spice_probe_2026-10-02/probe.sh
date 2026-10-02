P=$HOME/scratch/sram_probe
ulimit -v 3000000
[ -f $P/result.csv ] || echo "start,end,tag,tran_step,tstop,elapsed_s,rc,max_rss_kB" > $P/result.csv
( while kill -0 $$ 2>/dev/null; do
    r=$(ps -C ngspice -o rss=,etimes= | head -1)
    [ -n "$r" ] && echo "$(date '+%F %T') $r" >> $P/mem.log
    sleep 60
  done ) &
while read -r tag st ts; do
  grep -q ",$tag," $P/result.csv && continue
  t0=$(date +%s); s=$(date '+%F %T')
  /usr/bin/time -v -o $P/$tag.time timeout 7200 env OMP_NUM_THREADS=1 ngspice -b -o $P/$tag.log $P/$tag.sp
  rc=$?; t1=$(date +%s)
  rss=$(awk -F': ' '/Maximum resident set size/{print $2}' $P/$tag.time)
  echo "$s,$(date '+%F %T'),$tag,$st,$ts,$((t1 - t0)),$rc,${rss:-NA}" >> $P/result.csv
done < $P/runs.txt
