# Netgen pass of the lvs4 extraction (lvs4.sh stopped before Netgen: power guard, laptop on battery). Then the canary.
set -u
cd $HOME/mnist_cnn_asic
R=$PWD/pnr/openlane/runs/p119_final_t1550_s2b
X=$R/21-magic-spiceextraction
N=$R/23-netgen-lvs
W=$HOME/s_lvsgds489b_2026-11-20
G=$PWD/scripts/run
PS=$(grep -o -E '/[^ ]*sky130_fd_sc_hd\.spice' $N/lvs_script.lvs | head -1)
if [ -e $HOME/runlogs/run_lvs489b_lvs.out ]; then echo "refuse: lvs log exists"; exit 1; fi
echo "start $(date)"; export _TCL_ENV_IN=$N/_env.tcl
(cd $W/lvs; $G/run_guarded.sh lvs489b_lvs $HOME/runlogs $G/power_watch.sh -- netgen -batch source $W/lvs/lvs_script.lvs)
echo "== lvs"; grep -a -E 'Circuit 1 contains|Final result|match uniquely|do not match|failed pin|REFUSED' $HOME/runlogs/run_lvs489b_lvs.out | tail -6
echo "== failed cells"; grep -c 'Netlists do not match' $W/lvs/reports/lvs.netgen.rpt
if grep -a -q 'Circuits match uniquely' $HOME/runlogs/run_lvs489b_lvs.out; then
  sed -e "s#$X/mnist_cnn_top.spice#$W/canary.spice#g" -e "s#$N/#$W/lvs_canary/#g" -e "s#$PS#$W/lvs_cells.spice#g" $N/lvs_script.lvs > $W/lvs_canary/lvs_script.lvs
  (cd $W/lvs_canary; $G/run_guarded.sh lvs489b_canary $HOME/runlogs $G/power_watch.sh -- netgen -batch source $W/lvs_canary/lvs_script.lvs)
  echo "== canary"; grep -a -E 'Circuit 1 contains|Final result|match uniquely|do not match|failed pin|canary_open' $HOME/runlogs/run_lvs489b_canary.out | tail -8
else echo "canary skipped: lvs did not match"; fi
echo "end $(date)"
