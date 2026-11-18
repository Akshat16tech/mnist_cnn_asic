set -u
S=$1; V=$2
for c in max_ss_100C_1v60 max_ff_n40C_1v95; do
  for v in d0 d5 d10 nocrpr; do
    case $v in
      d0) L="set_timing_derate -early 1.00; set_timing_derate -late 1.00" ;;
      d5) L="set_timing_derate -early 0.95; set_timing_derate -late 1.05" ;;
      d10) L="set_timing_derate -early 0.90; set_timing_derate -late 1.10" ;;
      nocrpr) L="set sta_crpr_enabled 0; puts \"CRPR [set sta_crpr_enabled]\"" ;;
    esac
    awk -v L="$L" '{print} /^read_sdc/{print L}' $S/$c.tcl > $V/${c}_$v.tcl
    prlimit --as=4500000000 timeout 1800 openroad -no_init -no_splash -exit $V/${c}_$v.tcl < /dev/null > $V/${c}_$v.log 2>&1
    echo "$c $v rc $?"
  done
done
