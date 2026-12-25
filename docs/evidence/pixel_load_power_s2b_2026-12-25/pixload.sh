# F25-15: power while the host loads the pixels, clocks 1000 to 3000 of image 0. One SDF simulation, then one power report at nom_tt.
blk_pad=1
blk_o=$HOME/review_tmp/pixload_2026-12
blk_out=/mnt/c/Users/AKSHAT/Downloads/pixload_$(date +%H%M).txt
blk_repo=$HOME/mnist_cnn_asic
blk_why=
blk_done=$(cat "$HOME/review_tmp/gls_2026-12/result.csv" "$HOME/review_tmp/f500_w4/result.csv" 2>/dev/null | awk -F, '$1=="f500" && / MATCH /{s[$3]=1} END{n=0; for(k in s)n++; print n}')
if test "$blk_done" != 500; then blk_why="$blk_why; f500 has $blk_done of 500 images, no other run may start"; fi
if pgrep -x cvcsim > /dev/null; then blk_why="$blk_why; a simulation is running"; fi
if test "$(cat /sys/class/power_supply/BAT1/capacity 2>/dev/null || echo 100)" -le 25; then blk_why="$blk_why; SLEEP NOW, the battery is at 25 % or below"; fi
blk_free=$(awk '/^MemAvailable/{print int($2/1024)}' /proc/meminfo)
if test "$blk_free" -lt 3500; then blk_why="$blk_why; $blk_free MB of memory free, 3500 needed"; fi
if test "$(df --output=avail -m "$HOME" | tail -1)" -lt 4000; then blk_why="$blk_why; less than 4 GB of disk free"; fi
if test -e "$blk_o"; then blk_why="$blk_why; $blk_o exists"; fi
if test -n "$(git --no-optional-locks -C "$blk_repo" status --porcelain --untracked-files=all)"; then blk_why="$blk_why; the tree is not clean"; fi
blk_e=$blk_repo/docs/evidence; blk_g=$HOME/s_a24_win/w; blk_p=$HOME/g10_power_2026-11-18
blk_x=run3_sdf_max_ss_100C_1v60_15.5
blk_same() { if test "$(sha256sum "$1" 2>/dev/null | cut -c1-16)" = "$2"; then echo "ok $2 ${1##*/}"; else blk_why="$blk_why; ${1##*/} is missing or has another hash"; fi; }
{
echo "######## pixel load power, $(date '+%d %b %H:%M:%S'), HEAD $(git -C "$blk_repo" rev-parse --short HEAD)"
blk_same "$blk_g/run_gls3.sh" ace26328da46c0d1; blk_same "$blk_g/vw.vh" 2a03ccc8e96242eb; blk_same "$blk_g/shift3.py" 4dc8f8beb1ece4e1; blk_same "$blk_g/env_ren.sh" 063a049fa84cd1ce
blk_same "$blk_g/tb_gls.v" "$(sha256sum "$blk_e/activity_power_s2b_2026-11-18/sim/tb_gls.v" | cut -c1-16)"
blk_same "$blk_repo/pnr/openlane/runs/p119_final_t1550_s2b/final/odb/mnist_cnn_top.odb" ed0ce8b332ab6f4a
for blk_i in "$blk_p/pw_template.tcl" "$blk_p/xcount2.py" "$blk_g/${blk_x}_pool2/w0.vcd" "$blk_g/pixels_0.hex" "$blk_g/weights_all.hex" "$blk_g/nettype_wire.v" "$blk_g/arrmon.vh" "$blk_g/xcheck.vh"; do if test -s "$blk_i"; then :; else blk_why="$blk_why; missing $blk_i"; fi; done
if test "$(grep -c VCDFILE "$blk_p/pw_template.tcl" 2>/dev/null)" = 0; then blk_why="$blk_why; the power template has no VCDFILE"; fi
if openroad -version 2>&1 | grep -q ad808fd; then :; else blk_why="$blk_why; OpenROAD is not ad808fd"; fi
if test -n "$blk_why"; then echo "REFUSE${blk_why}"
else
mkdir -p "$blk_o"; cd "$blk_o" || exit 1
cp "$blk_g"/{run_gls3.sh,tb_gls.v,vw.vh,shift3.py,env_ren.sh,pixels_0.hex,weights_all.hex,nettype_wire.v,arrmon.vh,xcheck.vh} .
blk_pw() { sed -e "s#VCDFILE#$2#" "$blk_p/pw_template.tcl" > "pw_$1.tcl"; ( cd "$blk_repo" && nice -n 10 timeout 3600 openroad -no_init -no_splash -exit "$blk_o/pw_$1.tcl" < /dev/null ) > "pw_$1.log" 2>&1; echo "$1: $(grep -h Annotated "pw_$1.log" | head -1) $(grep -c 'TCL DONE' "pw_$1.log") done"; }
blk_mw() { awk '/^Total/{p=$5} END{printf "%.3f", p*1000}' "pw_$1.log"; }
echo "-- control: the pool2 window again"; blk_pw pool2 "$blk_g/${blk_x}_pool2/w0.vcd"; blk_c=$(blk_mw pool2); echo "pool2 $blk_c mW, 41.239 in the record"
if test "$blk_c" != 41.239; then echo "RESULT: STOP, the power set-up does not reproduce the record"
else
sed -i 's/vw_start = 0; vw_started = 0;/vw_start = 0; vw_started = 1;/' vw.vh; echo "-- vw.vh counts from clock 0 in place of the start write"; diff "$blk_g/vw.vh" vw.vh
( . ./env_ren.sh; sha256sum "$NL" "$LIB" "$SRAM" "$SDFDIR/max_ss_100C_1v60/mnist_cnn_top__max_ss_100C_1v60.sdf" tb_gls.v vw.vh pixels_0.hex weights_all.hex "$blk_p/pw_template.tcl" ) | tee inputs.sha256 | cut -c1-16,65-220
date '+%H:%M:%S simulation starts'
RUNTAG=_pixels IMGFILE=pixels_0.hex EXTRA_DEFS="+define+FV=0 +define+VW_WS=1000 +define+VW_WL=2000" nice -n 10 bash ./run_gls3.sh sdf:max_ss_100C_1v60@15.5
blk_d=$blk_o/${blk_x}_pixels; date '+%H:%M:%S simulation ended'; grep -hE '^RESULT|VCDWIN' "$blk_d/sim.log" | cut -c1-160; tail -1 result.csv | cut -c1-200
if grep -q '^RESULT.* MATCH .*x_reads=0 ' "$blk_d/sim.log" && grep -q 'dump on at clock 1000,' "$blk_d/sim.log" && grep -q 'dump off at clock 3000,' "$blk_d/sim.log" && test -s "$blk_d/w.vcd"; then
python3 shift3.py "$blk_d/w.vcd" "$blk_d/w0.vcd" 2000 15500; python3 "$blk_p/xcount2.py" "$blk_d/w0.vcd" > xcount_pixels.txt; head -3 xcount_pixels.txt
blk_pw pixels "$blk_d/w0.vcd"; grep -E '^(Sequential|Combinational|Clock|Macro|Pad|Total)' pw_pixels.log
blk_m=$(blk_mw pixels); awk -v p="$blk_m" 'BEGIN{if (p > 0) printf "RESULT: pixel load %.3f mW; over the 6,287 clocks before start %.4f uJ, beside 221.77 uJ for the inference\n", p, p*6287*15.5e-6; else print "RESULT: no power value"}' | tee energy.txt
else echo "RESULT: STOP, the run did not match or the window is wrong"; fi
fi
du -sh .
fi
echo "######## END OF PIXLOAD, $(date '+%H:%M:%S')"
} 2>&1 | tee "$blk_out"
