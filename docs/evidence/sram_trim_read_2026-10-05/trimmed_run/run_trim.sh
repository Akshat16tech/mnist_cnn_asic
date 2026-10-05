set -u
cd /home/ak_4682/scratch/sram_trim; echo "deck,rc,wall_s,max_rss_kB,sim_line" > result.csv
for d in t50_06 t50_11 t50_35; do
  if [ $d = t50_35 ]; then r11=$(awk -F, '$1=="t50_11" {print $2" "$3}' result.csv); set -- $r11; [ "${1:-1}" = 0 ] && [ "${2:-9999}" -lt 1800 ] || { echo "t50_35,skipped,0,na,t50_11 rc ${1:-na} wall ${2:-na} s (needs rc 0 and under 1800 s)" >> result.csv; continue; }; fi
  s=$(date +%s); touch run.flag; ( while [ -e run.flag ]; do echo "$(date +%T) $d $(ps -C ngspice -o rss= | sort -n | tail -1)" >> mem.log; sleep 30; done ) &
  ( ulimit -v 3000000; timeout 3600 /usr/bin/time -v -o $d.time ngspice -b $d.sp > $d.log 2>&1 ); rc=$?
  rm -f run.flag; e=$(( $(date +%s) - s ))
  m=$(grep -m1 'Maximum resident' $d.time 2> /dev/null | awk '{print $NF}')
  echo "$d,$rc,$e,${m:-na},$(grep -iE 'simulation time|tran.*(done|completed)|Elapsed|error' $d.log | tail -1 | tr ',' ' ' | cut -c1-100)" >> result.csv
done
echo "all done $(date '+%F %T')" >> result.csv
