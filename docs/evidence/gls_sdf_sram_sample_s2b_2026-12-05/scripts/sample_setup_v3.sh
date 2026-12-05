# sample_setup_v2.sh MODE   Builds ~/s_sample for the 40-run GLS sample with SRAM checks on. Copies only; launches nothing.
# MODE B (reviewed): SDF copies with only the SRAM SETUP and HOLD values rewritten from the FF and SS estimate libraries.
# MODE A: the GLS SDFs as written (SRAM limits from the TT Liberty at both corners).
# v2: exact estimate values enforced; testbench files checked against the sweep run folder; pgrep -x; $HOME paths.
set -euo pipefail
MODE=${1:?give A or B}; case "$MODE" in A|B) ;; *) echo "STOP: mode must be A or B"; exit 1 ;; esac
S=$HOME/s_sample; V=$HOME/s_v11b; I=$HOME/s_interp; G2=$HOME/scratch/gls_sram/sram_quiet_gls_v2.v; T2=$HOME/scratch/gls_sram/sky130_fd_sc_hd_tied_gls.v
SD=$HOME/gls_s2b_2026-10-30/s2b/ren/sdf; E=$HOME/mnist_cnn_asic/docs/evidence/sram_corner_est_sta_2026-10-06/lib
TT=$HOME/OpenLane/pdks/volare/sky130/volare/sky130/versions/0fe599b2afb6708d281543108caf8310912f54af/sky130A/libs.ref/sky130_sram_macros/lib/sky130_sram_1kbyte_1rw1r_8x1024_8_TT_1p8V_25C.lib
stop(){ echo "STOP: $*"; exit 1; }
if test -e $S; then stop "$S exists"; fi
[ "$(( $(pgrep -xc cvcsim || true) + $(pgrep -xc cvc64 || true) ))" = 0 ] || stop "cvcsim or cvc64 running"
chk(){ [ "$(sha256sum "$1" | cut -c1-16)" = "$2" ] || stop "$1 sha16 is not $2"; }
chk $G2 f0de67cead64d4b4; chk $T2 a3c1700bff5bf965; chk $V/run_gls3.sh ace26328da46c0d1; chk $V/pool.sh c3c41aa6400f99e3; chk $V/v11c.sh 9d9a94f2be1024de; chk $I/run_gls_interp.sh d7a828ea60594533
chk $TT 7cd70c91074a336d; chk $E/sky130_sram_1kbyte_1rw1r_8x1024_8_FF_1p95V_n40C_EST.lib 373afdb6d93d957d; chk $E/sky130_sram_1kbyte_1rw1r_8x1024_8_SS_1p6V_100C_EST.lib 4f2cbb6eb8838b6f
mkdir -p $S/pool/claims $S/guard
cp -p $V/tb_gls.v $V/weights_all.hex $V/nettype_wire.v $V/arrmon.vh $V/xcheck.vh $V/vw.vh $V/expected.txt $V/run_gls3.sh $I/run_gls_interp.sh $S/
chk $S/tb_gls.v 6a43173925b5a8f5; chk $S/xcheck.vh 505e9cf40a0db4ea; chk $S/arrmon.vh 047f6f2b8b4573a5; chk $S/vw.vh 2a03ccc8e96242eb
for f in tb_gls.v xcheck.vh arrmon.vh vw.vh; do cmp -s "$S/$f" "$V/$f" || stop "$f in $S differs from $V/$f"; done
for i in 0 1 2 40 78 117 155 180 193 231 270 308 340 346 384 423 449 460 461 499; do cp -p $V/pixels_$i.hex $S/; done
sed 's#/s_v11b#/s_sample#g' $V/pool.sh > $S/pool.sh; sed 's#/s_v11b#/s_sample#g' $V/v11c.sh > $S/v11c.sh
[ "$(diff $V/pool.sh $S/pool.sh | grep -c '^>' || true)" = 2 ] || stop "pool.sh copy differs in other than 2 lines"
[ "$(diff $V/v11c.sh $S/v11c.sh | grep -c '^>' || true)" = 1 ] || stop "v11c.sh copy differs in other than 1 line"
{ echo "# Sample rerun, mode $MODE: sweep settings with the GLS-only SRAM model and cell library copies."; echo ". $V/env_ren.sh"; echo "SRAM=$G2"; echo "LIB=$T2"; if [ "$MODE" = B ]; then echo "SDFDIR=$S/sdf_est"; fi; } > $S/env_ren.sh
echo "$MODE" > $S/MODE
if [ "$MODE" = B ]; then
python3 - "$SD" "$TT" "$E" "$S/sdf_est" <<'PY'
import sys, os, re
sd, tt, e, out = sys.argv[1:5]
WANT = {'FF_1p95V_n40C_EST': (0.06386, -0.03472), 'SS_1p6V_100C_EST': (0.19879, -0.10808)}
def seq(lib):
    s = []; kind = None; con = False
    for line in open(lib):
        m = re.search(r'timing_type\s*:\s*"?(\w+)', line)
        if m: kind = m.group(1)
        if re.search(r'(rise|fall)_constraint', line): con = True
        if con and 'values(' in line:
            s.append((kind, float(re.findall(r'-?\d+\.?\d*(?:e[-+]?\d+)?', line.split('values(', 1)[1])[0]))); con = False
    return s
a = seq(tt)
for corner, est in (('min_ff_n40C_1v95', 'FF_1p95V_n40C_EST'), ('max_ss_100C_1v60', 'SS_1p6V_100C_EST')):
    b = seq('%s/sky130_sram_1kbyte_1rw1r_8x1024_8_%s.lib' % (e, est))
    if not (len(a) == len(b) and all(x[0] == y[0] for x, y in zip(a, b))): sys.exit('STOP: constraint table order differs in ' + est)
    mp = {}
    for (k, x), (_, y) in zip(a, b):
        if mp.setdefault((k, x), y) == y: continue
        sys.exit('STOP: %s %s maps to two values in %s' % (k, x, est))
    got = (mp.get(('setup_rising', 0.103)), mp.get(('hold_rising', -0.056)))
    if None in got or abs(got[0] - WANT[est][0]) > 1e-9 or abs(got[1] - WANT[est][1]) > 1e-9: sys.exit('STOP: %s setup and hold are %s, expected exactly %s' % (est, got, WANT[est]))
    t = open('%s/%s/mnist_cnn_top__%s.sdf' % (sd, corner, corner)).read(); n = {'SETUP': 0, 'HOLD': 0}
    def rep(m):
        kind = 'setup_rising' if m.group(1) == 'SETUP' else 'hold_rising'; v = float(m.group(4))
        if (kind, v) not in (('setup_rising', 0.103), ('hold_rising', -0.056)): sys.exit('STOP: SDF %s value %s is not the expected TT value' % (m.group(1), v))
        if (kind, v) not in mp: sys.exit('STOP: no estimate value for %s %s' % (kind, v))
        n[m.group(1)] += 1; w = '%.6f' % mp[(kind, v)]
        return '(%s %s (%s) (%s:%s:%s))' % (m.group(1), m.group(2), m.group(3), w, w, w)
    parts = re.split(r'(?=\(CELL\s*\n)', t)
    for j, p in enumerate(parts):
        if 'CELLTYPE "sky130_sram_1kbyte_1rw1r_8x1024_8"' in p:
            parts[j] = re.sub(r'\((SETUP|HOLD) (\S+) \((posedge clk[01])\) \((-?[0-9.]+):\4:\4\)\)', rep, p)
    if not n == {'SETUP': 352, 'HOLD': 352}: sys.exit('STOP: %s rewrote %s, expected 352 and 352' % (corner, n))
    os.makedirs('%s/%s' % (out, corner)); open('%s/%s/mnist_cnn_top__%s.sdf' % (out, corner, corner), 'w').write(''.join(parts))
    print(corner, 'from', est, '| setup 0.103 ->', got[0], '| hold -0.056 ->', got[1], '| rewrites', n)
PY
fi
python3 - "$S" <<'PY'
import sys, os
S = sys.argv[1]; imgs = [0, 1, 2, 40, 78, 117, 155, 180, 193, 231, 270, 308, 340, 346, 384, 423, 449, 460, 461, 499]
q = [(c, i) for c in ('max_ss_100C_1v60', 'min_ff_n40C_1v95') for i in imgs if not (c == 'min_ff_n40C_1v95' and i == 180)]
open(S + '/pool/queue.txt', 'w').write(''.join('%s %d\n' % x for x in q)); os.mkdir(S + '/pool/claims/min_ff_n40C_1v95_180')
print('queue lines', len(q), '| claim for min_ff 180 made so the pool skips it')
PY
echo "s_sample ready, mode $MODE | env: $(tail -n +2 $S/env_ren.sh | tr '\n' ' ')"
