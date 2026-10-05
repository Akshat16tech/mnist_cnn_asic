# Bisect the X: same netlist and tb, (spec) tied specify-branch cell models vs (func) the shipped
# models with -DFUNCTIONAL -DUNIT_DELAY=#1, the setup the 48/48 Icarus runs used. Both in parallel.
set -u
cd "$(dirname "$0")"; . ./env.sh
ulimit -v 4000000
one() {  # name, library, defines...
  n=$1; lib=$2; shift 2; D=dbg2_$n; mkdir -p $D; cp tb_gls.v pixels.hex weights_all.hex xcheck.vh $D/
  ( cd $D && s=$(date +%s) && $C "$@" tb_gls.v $NL $V/primitives.v $SRAM -v $lib > compile.log 2>&1 && ./cvcsim > sim.log 2>&1; echo "$n rc=$? $(( $(date +%s) - s )) s" > done.txt )
}
one spec $LIB +define+XCHECK &
one func $V/sky130_fd_sc_hd.v +define+XCHECK +define+FUNCTIONAL "+define+UNIT_DELAY=#1" &
wait
