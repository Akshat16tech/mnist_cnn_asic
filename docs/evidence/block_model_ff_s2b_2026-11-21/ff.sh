set -u
cd /home/ak_4682/s315c_ff_2026-11-19
for p in openroad magic klayout yosys; do if pgrep -x $p > /dev/null; then echo "STOP $p running"; exit 1; fi; done
for t in ff ffnd mff; do /usr/bin/time -v prlimit --as=3000000000 timeout 900 openroad -no_splash -exit $t.tcl < /dev/null > $t.log 2>&1; echo "$t rc=$? $(date +%T)"; grep -E 'Startpoint|Endpoint|slack' $t.log; grep 'Maximum resident' $t.log; done
echo DONE
