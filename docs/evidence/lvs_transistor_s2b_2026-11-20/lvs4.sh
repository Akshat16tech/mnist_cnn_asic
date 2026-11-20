# Transistor-level LVS of s2b, second pass. Pinned Magic 8.3.489 extracts the signed GDS with the SRAM, conb_1 and diode_2 cells
# abstract; Netgen runs with the flow's environment against an LVS copy of the hd cell SPICE (special_nfet_01v8 named nfet_01v8,
# conb_1 and diode_2 as black boxes). Then the same LVS with one planted open if the first run matches. The repo is not written.
set -u
cd $HOME/mnist_cnn_asic
. scripts/magic_pin.sh || exit 1
S=$HOME/.local/lib/python3.10/site-packages/openlane/scripts/magic
R=$PWD/pnr/openlane/runs/p119_final_t1550_s2b
X=$R/21-magic-spiceextraction
N=$R/23-netgen-lvs
W=$HOME/s_lvsgds489b_2026-11-20
C=$HOME/s_night_2026-11-20
G=$PWD/scripts/run
PS=$HOME/OpenLane/pdks/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af/sky130A/libs.ref/sky130_fd_sc_hd/spice/sky130_fd_sc_hd.spice
echo "start $(date)"; echo "magic $(command -v magic) $(magic --version)"
mkdir -p $W
sed 's/^set ::env(MAGIC_EXT_USE_GDS) 0$/set ::env(MAGIC_EXT_USE_GDS) 1/' $X/_env.tcl > $W/env.tcl
echo 'set ::env(MAGIC_EXT_ABSTRACT_CELLS) {^sky130_sram_1kbyte_1rw1r_8x1024_8$ ^sky130_fd_sc_hd__conb_1$ ^sky130_fd_sc_hd__diode_2$}' >> $W/env.tcl
echo "== env diff"; diff $X/_env.tcl $W/env.tcl
$G/run_guarded.sh lvs489b_ext $HOME/runlogs $G/power_watch.sh -- env STEP_DIR=$W _TCL_ENV_IN=$W/env.tcl _MAGIC_SCRIPT=$S/extract_spice.tcl magic -dnull -noconsole -rcfile $PWD/pnr/openlane/sky130A.magicrc $S/wrapper.tcl
echo "== extraction"; grep -a -E 'revision|matched with|Failed to match' $HOME/runlogs/run_lvs489b_ext.out | head -6
ls -la $W/mnist_cnn_top.spice || exit 1
python3 $C/lvs_cells.py $PS $W/lvs_cells.spice sky130_fd_sc_hd__conb_1 sky130_fd_sc_hd__diode_2
export _TCL_ENV_IN=$N/_env.tcl
mkdir -p $W/lvs/reports $W/lvs_canary/reports
sed -e "s#$X/mnist_cnn_top.spice#$W/mnist_cnn_top.spice#g" -e "s#$N/#$W/lvs/#g" -e "s#$PS#$W/lvs_cells.spice#g" $N/lvs_script.lvs > $W/lvs/lvs_script.lvs
echo "== lvs script diff"; diff $N/lvs_script.lvs $W/lvs/lvs_script.lvs | cut -c1-120
(cd $W/lvs; $G/run_guarded.sh lvs489b_lvs $HOME/runlogs $G/power_watch.sh -- netgen -batch source $W/lvs/lvs_script.lvs)
echo "== lvs"; grep -a -E 'Reading setup|Circuit 1 contains|Final result|match uniquely|do not match|failed pin' $HOME/runlogs/run_lvs489b_lvs.out | tail -6
echo "== failed cells"; grep -a -B1 'Netlists do not match' $W/lvs/reports/lvs.netgen.rpt | grep -c 'do not match'
python3 $C/canary2.py $W/mnist_cnn_top.spice $W/canary.spice mnist_cnn_top > $W/lvs_canary/canary_patch.txt; cat $W/lvs_canary/canary_patch.txt
if grep -a -q 'Circuits match uniquely' $HOME/runlogs/run_lvs489b_lvs.out && grep -q 'patched True' $W/lvs_canary/canary_patch.txt; then
  sed -e "s#$X/mnist_cnn_top.spice#$W/canary.spice#g" -e "s#$N/#$W/lvs_canary/#g" -e "s#$PS#$W/lvs_cells.spice#g" $N/lvs_script.lvs > $W/lvs_canary/lvs_script.lvs
  (cd $W/lvs_canary; $G/run_guarded.sh lvs489b_canary $HOME/runlogs $G/power_watch.sh -- netgen -batch source $W/lvs_canary/lvs_script.lvs)
  echo "== canary"; grep -a -E 'Circuit 1 contains|Final result|match uniquely|do not match|failed pin|canary_open' $HOME/runlogs/run_lvs489b_canary.out | tail -8
else echo "canary skipped: lvs did not match or no plant"; fi
echo "end $(date)"
