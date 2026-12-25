# usage: bash fig_data.sh OUTDIR                (run from the repo root; reads logs, writes .dat files to OUTDIR)
set -u
O=$1; E=docs/evidence
A=$E/activity_power_s2b_2026-11-18/power; H=$E/activity_power_phases_s2b_2026-11-21
C=$E/activity_power_corners_s2b_2026-11-18/corners; K=$E/power_checks_s2b_2026-12-15
g='/^(Sequential|Combinational|Clock|Macro) /{v[$1]=$5*1000} END{printf "%s %.4f %.4f %.4f %.4f\n",lab,v["Macro"],v["Clock"],v["Sequential"],v["Combinational"]}'
comp='/^Total/{printf "%s %.4f %.4f %.4f\n",lab,$2*1000,$3*1000,$4*1000; exit}'
{ sed -n '/BEGIN_VECTORLESS/,/END_VECTORLESS/p' $A/pw_conv1.log | awk -v lab=vectorless "$comp"
  awk -v lab=data_zero "$comp" $E/lowpower_idle_s2b_2026-11-21/idle.log
  for p in load conv1 pool1 conv2 pool2 fc1 fc2; do f=$A/pw_$p.log; [ -f $f ] || f=$H/pw_$p.log
    sed -n '/BEGIN_VCD/,/END_VCD/p' $f | awk -v lab=$p "$comp"; done; } > $O/component.dat
{ sed -n '/BEGIN_VECTORLESS/,/END_VECTORLESS/p' $A/pw_conv1.log | awk -v lab=vectorless "$g"
  awk -v lab=data_zero "$g" $E/lowpower_idle_s2b_2026-11-21/idle.log
  for p in load conv1 pool1 conv2 pool2 fc1 fc2; do f=$A/pw_$p.log; [ -f $f ] || f=$H/pw_$p.log
    sed -n '/BEGIN_VCD/,/END_VCD/p' $f | awk -v lab=$p "$g"; done; } > $O/breakdown.dat
awk '/^(load|conv1|pool1|conv2|pool2|fc1|fc2|argmax) /{print $1,$2,$3,$4}' $H/energy.txt > $O/energy.dat
z() { sed -n "/TAG $2/,\$p" $1 | awk '/^Total/{print $5*1000; exit}'; }
v() { sed -n '/BEGIN_VCD/,/END_VCD/p' $1 | awk '/^Total/{print $5*1000}'; }
i=$(awk '/^Total/{print $5*1000; exit}' $E/lowpower_idle_s2b_2026-11-21/idle.log)
{ echo "ff_n40C_1.95V $(z $K/b_ff_zero.log global_zero) $(v $C/pw_ff_conv1.log)"
  echo "tt_025C_1.80V $i $(v $A/pw_conv1.log)"
  echo "ss_100C_1.60V $(z $K/c_ss_zero.log global_zero) $(v $C/pw_ss_conv1.log)"; } | awk '{printf "%s %.4f %.4f\n",$1,$2,$3-$2}' > $O/fixed_data.dat
P=$(ls -d $E/sram_port_counts_s2b_* 2>/dev/null | tail -1)
[ -n "$P" ] && awk 'BEGIN{split("load conv1 pool1 conv2 pool2 fc1 fc2 argmax",n," ")} /^TOTAL state [1-8] /{print n[$3],$NF,26.65291}' $P/totals_0.txt > $O/ports.dat
wc -l $O/*.dat
