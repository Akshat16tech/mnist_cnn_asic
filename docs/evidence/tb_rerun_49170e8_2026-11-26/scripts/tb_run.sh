L=$HOME/s_tb_logs; cd $HOME/s_tb/tb || exit 1; test -s "$1" || exit 1
while read n d extra; do
  echo "== $n $(date +%T)" | tee -a $L/summary.txt
  env COCOTB_RESULTS_FILE=$L/$n.xml $extra make -C $d $extra > $L/$n.log 2>&1; rc=$?
  python3 $HOME/s_231/tb_count.py $L/$n.xml $n $rc | tee -a $L/summary.txt
  if [ "${PIPESTATUS[0]}" = 0 ]; then :; else echo "STOP at $n" | tee -a $L/summary.txt; exit 1; fi
done < "$1"
echo "list $1 all passed $(date +%T)" | tee -a $L/summary.txt
