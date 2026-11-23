# A29 full extraction, capacitance and coupling on; exit 3 when magic fails or writes no .spice
W=$1; S=$2
cd "$W" || exit 4
echo "magic: $(command -v magic)"
STEP_DIR=$W _TCL_ENV_IN=$W/env.tcl _MAGIC_SCRIPT=$W/ext_cap.tcl magic -dnull -noconsole -rcfile $HOME/mnist_cnn_asic/pnr/openlane/sky130A.magicrc $S/wrapper.tcl
rc=$?
n=$(find "$W" -maxdepth 2 -name '*.spice' -size +0 -newer "$W/ext_cap.tcl" | wc -l)
echo "A29 RESULT magic_rc=$rc spice_files=$n"
find "$W" -maxdepth 2 -name '*.spice' -newer "$W/ext_cap.tcl" -exec ls -la {} +
if test "$rc" = 0 && test "$n" -gt 0; then exit 0; else exit 3; fi
