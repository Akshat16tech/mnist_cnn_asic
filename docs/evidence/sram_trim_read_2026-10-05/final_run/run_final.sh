set -u
cd /home/ak_4682/scratch/sram_final; echo "deck,rc,wall_s,max_rss_kB,note" > result.csv
s=$(date +%s); touch run.flag; ( while [ -e run.flag ]; do echo "$(date +%T) $(ps -C ngspice -o rss= | sort -n | tail -1)" >> mem.log; sleep 30; done ) &
( ulimit -v 3000000; timeout 7200 /usr/bin/time -v -o f_read.time ngspice -b -r f_read.raw f_read.sp > f_read.log 2>&1 ); rc=$?
rm -f run.flag; e=$(( $(date +%s) - s ))
m=$(grep -m1 'Maximum resident' f_read.time 2> /dev/null | awk '{print $NF}')
echo "f_read,$rc,$e,${m:-na},$(grep -iE 'error|malloc|total analysis|elapsed' f_read.log | tail -1 | tr ',' ' ' | cut -c1-100)" >> result.csv
echo "all done $(date '+%F %T')" >> result.csv
