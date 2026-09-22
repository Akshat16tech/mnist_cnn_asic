#!/usr/bin/env bash
set -o pipefail
cd "$HOME/mnist_cnn_asic"
TS=$(date +%F_%H-%M-%S)
MASTER="logs/drt_resume_${TS}.log"
MEM="logs/drt_resume_${TS}.mem"
( while :; do
    echo "$(date +%T) $(free -m | awk '/Mem:/{print "used="$3" avail="$7}') \
$(ps -eo rss,comm --sort=-rss | awk 'NR==2{printf "top=%s(%s)", $2, $1}')"
    sleep 15
  done ) >> "$MEM" 2>&1 &
SAMPLER=$!
echo "START $(date -Is)" | tee -a "$MASTER"
/usr/bin/time -v <<< PUT_THE_drt2_final_COMMAND_HERE >>> 2>&1 | tee -a "$MASTER"
echo "END $(date -Is) rc=$?" | tee -a "$MASTER"
kill $SAMPLER 2>/dev/null
