# Noise sample: the baseline tree rerun to the end of global-route timing repair at a 20 ns clock
# with placement density 39 instead of 40, then the post-global-route max_ss STA. Same recipe as
# p2n_runs.sh; only PL_TARGET_DENSITY_PCT differs. Appends one row to progress.csv.
set -u
P=/home/ak_4682/scratch/p2_noise
PS=/mnt/c/Windows/System32/WindowsPowerShell/v1.0/powershell.exe
power_ok() { [ "$($PS -NoProfile -Command "(Get-CimInstance -Namespace root/wmi -ClassName BatteryStatus).PowerOnline" | tr -d '\r')" = True ]; }
log() { echo "$(date '+%F %T') $*" >> "$P/runs.log"; }
tree=$P/before; tag=p2n_before_20ns_d39; n=4
if power_ok; then :; else log "SKIP $tag: on battery"; exit 0; fi
cd "$tree" || { log "no tree $tree"; exit 1; }
set -a; . "$tree/pnr/openlane/rc_calibration.env"; set +a
log "START $tag in $tree ($(git -C "$tree" rev-parse --short HEAD), dirty: $(git -C "$tree" status --porcelain | tr '\n' ' ')), PL_TARGET_DENSITY_PCT=39"
nice -n 10 bash scripts/run_flow.sh "$tag" --to OpenROAD.ResizerTimingPostGRT \
  -c CLOCK_PERIOD=20 -c PL_TARGET_DENSITY_PCT=39 -c PNR_SDC_FILE=$P/sdc20/constraints_pnr.sdc -c SIGNOFF_SDC_FILE=$P/sdc20/constraints.sdc \
  > "$P/flow_$tag.out" 2>&1
rc=$?; log "FLOW END $tag rc=$rc"
S=$(ls -d "$tree/pnr/openlane/runs/$tag"/*-openroad-resizertimingpostgrt 2>/dev/null | head -1)
if [ -z "$S" ]; then log "no resizertimingpostgrt step for $tag"; echo "$n,$tag,flow_rc_$rc,no_step" >> "$P/progress.csv"; exit 1; fi
mkdir -p "$P/sta_$tag"
ODB=$S/mnist_cnn_top.odb STEP_ENV=$S/_env.tcl SDC=$S/mnist_cnn_top.sdc OUT=$P/sta_$tag \
  nice -n 10 openroad -no_init -no_splash -exit "$P/sta_grt.tcl" > "$P/sta_$tag/sta.log" 2>&1
log "STA END $tag rc=$? $(grep -E '^worst slack' "$P/sta_$tag/sta.log")"
echo "$n,$tag,flow_rc_$rc,$(grep -E '^worst slack' "$P/sta_$tag/sta.log" | awk '{print $3}')" >> "$P/progress.csv"
log "ALL DONE"
