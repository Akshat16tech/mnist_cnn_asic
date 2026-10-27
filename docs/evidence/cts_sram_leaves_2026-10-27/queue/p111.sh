cd ~/mnist_cnn_asic || exit 1
D=~/runlogs/p111_done.txt
VP=${VP:-/home/ak_4682/OpenLane/pdks/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af/sky130A/libs.ref}
FF=$VP/sky130_fd_sc_hd/lib/sky130_fd_sc_hd__ff_n40C_1v95.lib; SR=$VP/sky130_sram_macros/lib/sky130_sram_1kbyte_1rw1r_8x1024_8_TT_1p8V_25C.lib; TT=$VP/sky130_fd_sc_hd/lib/sky130_fd_sc_hd__tt_025C_1v80.lib
log() { echo "$(date +%F_%T) $*" >> $D; }
log "queue start"
for v in ctsss cd50; do
  C=pnr/openlane/config_ring_c40_h10_$v.json; P=p111_ring_c40h10_${v}_pdn; T=p111_19ns_ring_c40h10_$v; E=$HOME/eco_ant_${v}_2026-10-26; A=p111_19ns_ring_c40h10_${v}_ant
  for x in pnr/openlane/runs/$P pnr/openlane/runs/$T $E pnr/openlane/runs/$A; do [ -e $x ] && { log "$v SKIP: $x exists"; continue 2; }; done
  RUN_FLOW_CONFIG=$PWD/$C bash scripts/run_flow.sh $P --to OpenROAD.GeneratePDN > ~/runlogs/$P.out 2>&1; rc=$?
  L=$(ls pnr/openlane/runs/$P/*-openroad-generatepdn/*.log 2>/dev/null | head -1)
  if [ -z "$L" ]; then log "$v pdn rc $rc NO PDN LOG, variant stopped"; continue; fi
  n110=$(grep -c PDN-0110 $L); n178=$(grep -c PDN-0178 $L); n179=$(grep -c PDN-0179 $L); ne=$(grep -c '\[ERROR' $L)
  O=$(ls pnr/openlane/runs/$P/*-openroad-generatepdn/*.odb | head -1)
  { echo "read_liberty {$FF}"; echo "read_liberty {$SR}"; echo "read_db {$O}"; echo 'foreach net {VDD VSS} { if {[catch {check_power_grid -net $net} m]} { puts "CPG $net ERROR $m" } else { puts "CPG $net OK $m" } }'; echo exit; } > ~/runlogs/${P}_cpg.tcl
  timeout 900 openroad -no_init -no_splash -exit ~/runlogs/${P}_cpg.tcl < /dev/null > ~/runlogs/${P}_cpg.log 2>&1
  nc=$(grep -c 'PSM-0040' ~/runlogs/${P}_cpg.log)
  log "$v pdn rc $rc PDN-0110 $n110 PDN-0178 $n178 PDN-0179 $n179 ERROR $ne connected $nc/2"
  if [ "$rc" = 0 ] && [ "$n178" = 0 ] && [ "$n179" = 0 ] && [ "$ne" = 0 ] && [ "$nc" = 2 ]; then :; else log "$v STOP: PDN gate failed"; continue; fi
  RUN_FLOW_CONFIG=$PWD/$C bash scripts/run_flow.sh $T > ~/runlogs/$T.out 2>&1; rc=$?
  log "$T rc $rc final $([ -s pnr/openlane/runs/$T/final/metrics.json ] && echo yes || echo no)"
  if [ "$rc" = 0 ] && [ -s pnr/openlane/runs/$T/final/metrics.json ]; then :; else log "$v STOP: full run failed"; continue; fi
  ECO_LIB=$TT bash scripts/eco/antenna_post_route.sh pnr/openlane/runs/$T $E > ~/runlogs/${T}_eco.out 2>&1; erc=$?
  log "$v eco rc $erc state $([ -s $E/state_eco.json ] && echo yes || echo no)"
  if [ "$erc" = 0 ] && [ -s $E/state_eco.json ]; then :; else log "$v STOP: ECO failed"; continue; fi
  RUN_FLOW_CONFIG=$PWD/$C bash scripts/run_flow.sh $A --from Odb.RemoveRoutingObstructions -i $E/state_eco.json > ~/runlogs/$A.out 2>&1; rc=$?
  log "$A rc $rc final $([ -s pnr/openlane/runs/$A/final/metrics.json ] && echo yes || echo no)"
done
log "queue end"
