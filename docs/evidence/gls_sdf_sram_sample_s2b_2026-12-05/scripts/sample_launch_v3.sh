# sample_launch_v2.sh: starts the 40-run sample in ~/s_sample through run_guarded.sh with power_watch.sh.
# Job 1: image 180 at min_ff, interpreted (the compiled build crashes on it); watched as cvc64; capped at 6000 s.
# Jobs 2 to 4: pool workers. Job 5: a pool worker that waits for job 1's process group, so at most 4 simulations run at once.
# Workers are capped at 34217 s each: run_guarded.sh caps a whole process group, not one image, so the cap is twice the
# expected share per worker (68434 s of compiled sweep time for the 39 queued runs over 4 workers).
# v2: refuses unless MODE is B and the battery is at 35 percent or more; pgrep -x; $HOME paths.
set -u
S=$HOME/s_sample; R=$HOME/mnist_cnn_asic/scripts/run; L=$S/guard; PSH=/mnt/c/Windows/System32/WindowsPowerShell/v1.0/powershell.exe
stop(){ echo "STOP: $*"; exit 1; }
cd $S || stop "no $S"
[ "$(cat MODE 2>/dev/null)" = B ] || stop "MODE is not B"
[ "$(( $(pgrep -xc cvcsim || true) + $(pgrep -xc cvc64 || true) ))" = 0 ] || stop "cvcsim or cvc64 running"
[ "$(wc -l < pool/queue.txt)" = 39 ] || stop "queue is not 39 lines"
if test -e result.csv; then stop "result.csv exists"; fi
ch=$($PSH -NoProfile -Command "(Get-CimInstance Win32_Battery).EstimatedChargeRemaining" 2>/dev/null | tr -d '\r' | head -n 1)
case "$ch" in ''|*[^0-9]*) stop "cannot read the battery charge (got '$ch')" ;; esac
[ "$ch" -ge 35 ] || stop "battery at $ch percent, below 35"
echo "battery $ch percent"
SIM_NAME=cvc64 GUARD_MAX_S=6000 nohup bash $R/run_guarded.sh s_i180 $L $R/power_watch.sh -- env RUNTAG=_img180 IMGFILE=pixels_180.hex EXTRA_DEFS="+define+FV=0 +define+IMGNO=180 +define+EXPECTD=1" bash ./run_gls_interp.sh sdf:min_ff_n40C_1v95@15.5 > /dev/null 2>&1 &
n=0; until test -s $L/pgid_s_i180; do n=$((n+1)); if [ $n -gt 60 ]; then stop "job 1 did not start; see $L/guard_s_i180.log"; fi; sleep 1; done
PG=$(cat $L/pgid_s_i180)
for k in 1 2 3; do GUARD_MAX_S=34217 nohup bash $R/run_guarded.sh s_pool$k $L $R/power_watch.sh -- bash ./pool.sh 0 > /dev/null 2>&1 & sleep 5; done
GUARD_MAX_S=34217 nohup bash $R/run_guarded.sh s_pool4 $L $R/power_watch.sh -- bash ./pool.sh $PG > /dev/null 2>&1 &
sleep 30; for f in $L/guard_*.log; do echo "== $f"; tail -n 3 $f; done; echo "cvcsim $(pgrep -xc cvcsim || true) | cvc64 $(pgrep -xc cvc64 || true)"
