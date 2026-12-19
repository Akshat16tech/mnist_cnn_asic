c=$1; k=$2; f=$3; rc=${c%%_*}
P=~/mnist_cnn_asic/docs/evidence/path_groups_s2b_2026-11-18
sed "s#^read_spef .*#read_spef {$PWD/${k}_${rc}_$f.spef}#" $P/$c.tcl > $k.$c.$f.tcl
s=$(date +%s)
prlimit --as=3000000000 timeout 1800 openroad -no_splash -exit $k.$c.$f.tcl < /dev/null > $k.$c.$f.log 2>&1
echo "$c $k x$f rc=$? secs=$(( $(date +%s) - s )) setup: $(grep 'PG all max 1 ' $k.$c.$f.log) hold: $(grep 'PG all min 1 ' $k.$c.$f.log)"
