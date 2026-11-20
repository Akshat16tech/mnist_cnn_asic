# shellcheck shell=bash
# p119h: ECO pass 5 strike 2b of the 15.5 ns layout (p63 structure), 10-29. Usage: bash p119h_v1.sh
# Same as p119g_v2.sh (strike 1: pass-4 list + 193 address driver swaps) plus a buf_12 next to each of the 121 address pins
# above 0.070 ns in the strike-1 slews (make_eco_lists.py list --band 0.070 -> list_2b.tsv, inserted by scripts/eco/insert.tcl
# through the wrapper slew_insert_v1.tcl). ECO_LOOPS 4: strike 1 reached antenna 0 only on loop 3 of 3.
# Starts from the flow run p119_final_t1550; resumes as p119_final_t1550_s2b; then the 0.60 rescan and the address slews.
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
log "p119h start (pass 5 strike 2b: pass-4 list + 193 swaps + 121 address pin buffers)"
S=~/runlogs/p119_final_t1550_pass4.tsv; V3=$K/slew_buffers_v3.tcl; SW=$HOME/addr_p119_lists_2026-10-29/swaps.txt; L2=$HOME/addr_p119_lists_2026-10-29/list_2b.tsv; WR=$K/slew_insert_v1.tcl
for f in $S $SW $L2 $WR scripts/eco/insert.tcl $V3 $K/margin_scan_v2.sh $K/slewfix_v2.py scripts/eco/split_fanout.tcl scripts/eco/make_eco_lists.py; do [ -s $f ] || stop "$f missing"; done
[ "$(sha256sum $V3 | cut -c1-16)" = e7290073296fd9ff ] || stop "slew_buffers_v3.tcl hash differs"
NSW=$(tr " " "\n" < $SW | grep -c .); [ "$NSW" = 386 ] || stop "swaps.txt has $NSW words, want 386 (193 pairs)"
NL2=$(grep -c . $L2); [ "$NL2" = 121 ] || stop "list_2b.tsv has $NL2 rows, want 121"
grep -q 'ECO_SLEW_TCL' scripts/eco/antenna_post_route.tcl || stop "antenna_post_route.tcl has no ECO_SLEW_TCL hook"
C=pnr/openlane/config_final_t1550.json; T=p119_final_t1550; A=p119_final_t1550_s2b; E=$HOME/eco_p119_t1550_s2b
[ -s pnr/openlane/runs/$T/final/metrics.json ] || stop "full run $T has no final metrics"
for x in pnr/openlane/runs/$A $E; do [ -e $x ] && stop "$x exists"; done
log "config $C sha $(sha256sum $C | cut -c1-16); list $S sha $(sha256sum $S | cut -c1-16) rows $(tail -n +2 $S | grep -c .); swaps $SW sha $(sha256sum $SW | cut -c1-16) pairs $((NSW / 2)); list_2b $L2 sha $(sha256sum $L2 | cut -c1-16) rows $NL2; wrapper sha $(sha256sum $WR | cut -c1-16)"
gate eco5s2b || stop gate
env ECO_LIB=$TT ECO_SPLIT_TCL=$PWD/scripts/eco/split_fanout.tcl ECO_SLEW_TCL=$WR ECO_SLEW_REAL=$V3 ECO_SLEW_TSV=$S ECO_SWAPS="$(cat $SW)" ECO_INSERT=$PWD/scripts/eco/insert.tcl ECO_FAIL=$L2 ECO_NADDR=121 ECO_NCLK=0 ECO_LOOPS=4 \
  bash scripts/eco/antenna_post_route.sh pnr/openlane/runs/$T $E > ~/runlogs/eco_p119_t1550_s2b.out 2>&1; r=$?
log "eco s2b rc $r state $([ -s $E/state_eco.json ] && echo yes || echo no) $(grep -E '^ECO: (slew buffers|strike2 inserted|slew_insert|split:.*inserted|swaps done|done)' $E/eco.log | tr '\n' ' ')"
[ "$r" = 0 ] && [ -s $E/state_eco.json ] || stop "ECO s2b failed (rc 3 = antenna left after the loops)"
python3 $K/clkpins_v1.py $E/eco.nl.v ~/runlogs/${T}_clkpins_s2b.tsv >> $D 2>&1; log "clkpins after s2b rc $? rows $(tail -n +2 ~/runlogs/${T}_clkpins_s2b.tsv 2>/dev/null | grep -c .)"
gate $A || stop gate
RUN_FLOW_CONFIG=$PWD/$C bash scripts/run_flow.sh $A --from Odb.RemoveRoutingObstructions -i $E/state_eco.json > ~/runlogs/$A.out 2>&1; rc=$?
log "$A from s2b rc $rc final $([ -s pnr/openlane/runs/$A/final/metrics.json ] && echo yes || echo no)"
[ -s pnr/openlane/runs/$A/final/metrics.json ] || stop "$A has no final metrics"
R=pnr/openlane/runs/$A O=$HOME/scan_p119_t1550_s2b_m060 S=~/runlogs/${A}_m060.tsv bash $K/margin_scan_v2.sh > ~/runlogs/${A}_m060.out 2>&1
log "rescan of $A rc $? rows at 0.60 $(tail -n +2 ~/runlogs/${A}_m060.tsv 2>/dev/null | grep -c .)"
python3 scripts/eco/make_eco_lists.py slews pnr/openlane/runs/$A ~/runlogs/${A}_addr.tsv > ~/runlogs/${A}_addr.out 2>&1
log "address pins of $A at worst corner: $(awk -F'\t' '$2+0>0{n++; if($2>0.077)a++; if($2>0.070)b++; if($2>m)m=$2} END{printf "pins %d >0.077 %d >0.070 %d worst %.4f", n, a, b, m}' ~/runlogs/${A}_addr.tsv)"
log "queue end"
