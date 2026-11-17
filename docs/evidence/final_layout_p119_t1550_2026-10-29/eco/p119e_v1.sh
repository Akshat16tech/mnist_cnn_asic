# p119e: ECO pass 3 of the final layout (15.5 ns) with the 0.60 ns slew margin list, 10-28. Usage: bash p119e_v1.sh
# Starts from the same flow run as passes 1 and 2 (p119_final_t1550), with ECO_SLEW_TCL = slew_buffers_v3.tcl and
# ECO_SLEW_TSV = ~/runlogs/p119_final_t1550_m060.tsv (SRAM input pins and SRAM clock pins buffered at the macro
# edge, weak standard-cell drivers upsized). Then the flow resumes as p119_final_t1550_ant3 and margin_scan_v2.sh
# rescans the result at 0.60 ns. Same headroom gate as p119r (D: free + free space inside ext4.vhdx).
cd ~/mnist_cnn_asic || exit 1
K=$HOME/tools_2026-10-28; D=~/runlogs/p119_done.txt; MIN=${MIN:-8}
VP=/home/ak_4682/OpenLane/pdks/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af/sky130A/libs.ref
TT=$VP/sky130_fd_sc_hd/lib/sky130_fd_sc_hd__tt_025C_1v80.lib
log() { echo "$(date +%F_%T) $*" >> $D; }
dfree() { [ -n "${DFREE:-}" ] && { echo "$DFREE"; return; }
  local d v u; d=$(/mnt/c/Windows/System32/WindowsPowerShell/v1.0/powershell.exe -NoProfile -Command "[math]::Floor((Get-PSDrive D).Free/1GB)" | tr -d '\r')
  v=$(/mnt/c/Windows/System32/WindowsPowerShell/v1.0/powershell.exe -NoProfile -Command "(Get-Item D:\WSL_Ubuntu\ext4.vhdx).Length" | tr -d '\r'); u=$(df -B1 / | tail -1 | awk '{print $3}')
  case "$d$v$u" in ''|*[!0-9]*) echo "x"; return;; esac; echo $(( d + (v - u) / 1073741824 )); }
gate() { local f; f=$(dfree); case "$f" in ''|*[!0-9]*) log "STOP: D: free space unreadable ($f) before $1"; return 1;; esac
  if [ "$f" -lt "$MIN" ]; then log "STOP: D: free $f GB < $MIN before $1"; return 1; fi; log "D: free $f GB before $1"; }
stop() { log "STOP: $*"; log "queue end"; exit 1; }
log "p119e start (ECO pass 3, 0.60 ns margin)"
S=~/runlogs/p119_final_t1550_m060.tsv; V3=$K/slew_buffers_v3.tcl
for f in $S $V3 $K/margin_scan_v2.sh $K/slewfix_v2.py scripts/eco/split_fanout.tcl; do [ -s $f ] || stop "$f missing"; done
[ "$(sha256sum $V3 | cut -c1-16)" = e7290073296fd9ff ] || stop "slew_buffers_v3.tcl hash differs"
grep -q 'ECO_SLEW_TCL' scripts/eco/antenna_post_route.tcl || stop "antenna_post_route.tcl has no ECO_SLEW_TCL hook"
C=pnr/openlane/config_final_t1550.json; T=p119_final_t1550; A=p119_final_t1550_ant3; E=$HOME/eco_p119_t1550_pass3
[ -s pnr/openlane/runs/$T/final/metrics.json ] || stop "full run $T has no final metrics"
for x in pnr/openlane/runs/$A $E; do [ -e $x ] && stop "$x exists"; done
log "config $C sha $(sha256sum $C | cut -c1-16); list $S sha $(sha256sum $S | cut -c1-16) rows $(tail -n +2 $S | grep -c .)"
gate eco3 || stop gate
env ECO_LIB=$TT ECO_SPLIT_TCL=$PWD/scripts/eco/split_fanout.tcl ECO_SLEW_TCL=$V3 ECO_SLEW_TSV=$S \
  bash scripts/eco/antenna_post_route.sh pnr/openlane/runs/$T $E > ~/runlogs/eco_p119_t1550_pass3.out 2>&1; r=$?
log "eco pass3 rc $r state $([ -s $E/state_eco.json ] && echo yes || echo no) $(grep -E '^ECO: (slew buffers|split:.*inserted|done)' $E/eco.log | tr '\n' ' ')"
[ "$r" = 0 ] && [ -s $E/state_eco.json ] || stop "ECO pass 3 failed (rc 3 = antenna left after the loops)"
python3 $K/clkpins_v1.py $E/eco.nl.v ~/runlogs/${T}_clkpins3.tsv >> $D 2>&1; log "clkpins after pass 3 rc $? rows $(tail -n +2 ~/runlogs/${T}_clkpins3.tsv 2>/dev/null | grep -c .)"
gate $A || stop gate
RUN_FLOW_CONFIG=$PWD/$C bash scripts/run_flow.sh $A --from Odb.RemoveRoutingObstructions -i $E/state_eco.json > ~/runlogs/$A.out 2>&1; rc=$?
log "$A from pass3 rc $rc final $([ -s pnr/openlane/runs/$A/final/metrics.json ] && echo yes || echo no)"
[ -s pnr/openlane/runs/$A/final/metrics.json ] || stop "$A has no final metrics"
R=pnr/openlane/runs/$A O=$HOME/scan_p119_t1550_ant3_m060 S=~/runlogs/${A}_m060.tsv bash $K/margin_scan_v2.sh > ~/runlogs/${A}_m060.out 2>&1
log "rescan of $A rc $? rows at 0.60 $(tail -n +2 ~/runlogs/${A}_m060.tsv 2>/dev/null | grep -c .)"
log "queue end"
