set -u
# Step 1522 (item 4): STA check types and parasitic annotation on p63_19ns_eco at max_ss and min_ff, the RTL proof that
# SRAM port 0 is never read, and one evidence commit + one ledger row. No push. Runs OpenSTA twice (outputs first in
# ~/scratch/s1522, copied into the evidence only after every gate passes).
cd $HOME/mnist_cnn_asic
O=$HOME/scratch/s1522; RD=$HOME/scratch/p51/tree/pnr/openlane/runs/p63_19ns_eco; B=sky130_sram_1kbyte_1rw1r_8x1024_8
CPD=docs/evidence/clock_period_eco2_2026-09-30; LIBD=docs/evidence/sram_corner_est_sta_2026-10-06/lib
TSV=$HOME/scratch/s1520/classified.tsv; DRV=$HOME/scratch/s1519/drivers.txt; E=docs/evidence/sta_checks_19ns_2026-10-12; L=forensics/evidence_ledger.csv
[ "$(git rev-parse --short HEAD)" = c25ac5f ] || { echo "STOP: HEAD is $(git rev-parse --short HEAD), want c25ac5f"; exit 1; }
[ -z "$(git status --porcelain)" ] || { echo "STOP: working tree not clean"; exit 1; }
for p in $O $E; do [ -e $p ] && { echo "STOP: $p exists"; exit 1; }; done
for f in $TSV $DRV $RD/final/metrics.json syn/constraints.sdc $CPD/max_ss_100C_1v60.tcl $CPD/min_ff_n40C_1v95.tcl $LIBD/${B}_SS_1p6V_100C_EST.lib $LIBD/${B}_FF_1p95V_n40C_EST.lib; do
  [ -s $f ] || { echo "FAIL: missing $f"; exit 1; }; done
mkdir -p $O
# ---- (1) RTL: every SRAM instance leaves dout0 open or tied to a signal nothing reads; dout1 connected
python3 - $O/rtl_dout_check.txt <<'PY' || { echo "STOP: the RTL check did not pass (see above); nothing committed"; exit 1; }
import re, subprocess, sys
fs = [f for f in subprocess.run(['git', 'ls-files', 'rtl'], capture_output=True, text=True).stdout.split() if re.search(r'\.s?v$', f) and not f.startswith('rtl/sram_models/')]
out, bad, n = [], [], 0
decl = re.compile(r'^\s*(wire|logic|reg|output|input|inout)\b')
for f in fs:
    t = open(f, errors='replace').read()
    for m in re.finditer(r'sky130_sram_1kbyte_1rw1r_8x1024_8\s+(?:#\s*\(.*?\)\s*)?([\\\w.\[\]$]+)\s*\((.*?)\)\s*;', t, re.S):
        n += 1; inst, body = m.group(1), m.group(2)
        line = t[:m.start()].count('\n') + 1; end = t[:m.end()].count('\n') + 1
        d0 = re.search(r'\.dout0\s*\(([^()]*(?:\([^()]*\)[^()]*)*)\)', body); d1 = re.search(r'\.dout1\s*\(([^()]*(?:\([^()]*\)[^()]*)*)\)', body)
        e0 = d0.group(1).strip() if d0 else None; e1 = d1.group(1).strip() if d1 else None
        out.append('%s:%d instance %s: dout0 %s; dout1 %s' % (f, line, inst, 'not in the port list' if e0 is None else repr(e0), repr(e1)))
        if not e1: bad.append('%s:%d %s: dout1 not connected' % (f, line, inst))
        for tok in set(re.findall(r'[A-Za-z_][A-Za-z0-9_$]*', e0 or '')) - {'i', 'g', 'genvar'}:
            for k, l in enumerate(t.split('\n'), 1):
                if line <= k <= end: continue
                if decl.match(l):
                    if re.match(r'^\s*(output|inout)\b', l) and re.search(r'(?:^|[^\w$])%s(?:[^\w$]|$)' % re.escape(tok), l): bad.append('%s:%d dout0 signal %s leaves the module as a port: %s' % (f, k, tok, l.strip()[:120]))
                    continue
                if re.search(r'(?:^|[^\w$])%s(?:[^\w$]|$)' % re.escape(tok), l): bad.append('%s:%d reads dout0 signal %s: %s' % (f, k, tok, l.strip()[:120]))
print('== RTL files examined %d; SRAM instantiations found %d' % (len(fs), n))
for x in out: print('   ' + x)
for x in bad: print('   PROBLEM ' + x)
open(sys.argv[1], 'w').write('\n'.join(out + ['PROBLEM ' + x for x in bad]) + '\n')
sys.exit(0 if n >= 1 and not bad else 1)
PY
# ---- (2) DEF table from step 1520 and the 2026-10-05 cross-reference
python3 - $TSV <<'PY' || { echo "STOP: classified.tsv is not 106 + 44 + 88 = 238 as read; nothing committed"; exit 1; }
import sys, re
from collections import Counter
R = [l.rstrip('\n').split('\t') for l in open(sys.argv[1])][1:]
c = Counter(r[3] for r in R)
d0 = [r for r in R if r[3] == 'OTHER']
ok0 = all(re.search(r'/dout0\[[0-7]\]$', r[0]) and r[1] == 'sky130_sram_1kbyte_1rw1r_8x1024_8' and r[2] == 'no_net' for r in d0)
inst = Counter(r[0].rsplit('/', 1)[0] for r in d0)
print('== DEF table: %d rows; %s; OTHER rows all SRAM dout0 without a net: %s; macros %d with %s pins each' % (len(R), dict(c), ok0, len(inst), sorted(set(inst.values()))))
print('== dout1 rows in the table: %d' % sum(1 for r in R if '/dout1[' in r[0]))
sys.exit(0 if len(R) == 238 and c == {'clkload_no_net': 106, 'tie': 44, 'OTHER': 88} and ok0 and len(inst) == 11 and set(inst.values()) == {8} and not any('/dout1[' in r[0] for r in R) else 1)
PY
X=$(git grep -n -F '88 implicit' -- docs/evidence | head -n 1); [ -n "$X" ] || { echo "STOP: no '88 implicit' line in docs/evidence"; exit 1; }; echo "== 2026-10-05 cross-reference: $X" | cut -c1-220; echo "$X" > $O/xref_2026-10-05.txt
# ---- (3) STA: max_ss with the SS SRAM estimate, min_ff with the FF estimate
for c in max_ss_100C_1v60:SS_1p6V_100C min_ff_n40C_1v95:FF_1p95V_n40C; do n=${c%%:*}; k=${c#*:}
  grep -E '^(read_liberty|read_db|read_spef)( |$)' $CPD/$n.tcl | awk -v L="$PWD/$LIBD/${B}_${k}_EST.lib" -v B="$B" '{ if (index($0, "sky130_sram_macros/lib/" B "_TT_1p8V_25C.lib")) print "read_liberty {" L "}"; else print }' \
    | sed -E "s#[^ {]*so_ef854d9_eco2/final/#$RD/final/#" > $O/$n.tcl
  printf 'read_sdc {%s}\nset_propagated_clock [all_clocks]\nputs "MARK annotation"\nreport_parasitic_annotation -report_unannotated\nputs "MARK check_types"\nreport_check_types -recovery -removal -min_pulse_width -max_slew -max_capacitance -max_fanout -violators\nputs "MARK end"\nexit\n' $PWD/syn/constraints.sdc >> $O/$n.tcl
  [ "$(grep -c "$RD/final/" $O/$n.tcl)" = 2 ] && [ "$(grep -c EST.lib $O/$n.tcl)" = 1 ] || { echo "STOP: $n.tcl does not read p63 odb+spef and one estimate lib"; exit 1; }
  ( timeout 1800 openroad -no_init -no_splash -exit $O/$n.tcl > $O/$n.log 2>&1 < /dev/null ); echo "== $n: openroad rc $?, $(wc -l < $O/$n.log) lines"
done
python3 - $O/max_ss_100C_1v60.log $O/min_ff_n40C_1v95.log $DRV $O/check_summary.txt <<'PY' || { echo "STOP: a check gate failed (see above; logs in ~/scratch/s1522); nothing committed"; exit 1; }
import sys, re
logs, drv, out = sys.argv[1:3], set(l.strip() for l in open(sys.argv[3]) if l.strip()), sys.argv[4]
addr = re.compile(r'^u_(img_buf|feat_buf|weight_buf)\S*\.u_sram/addr[01]\[\d+\]\s+0\.04\s+0\.0[0-7]\s+-0\.0[0-4]\s+\(VIOLATED\)$')
lines, ok = [], True
for p in logs:
    L = [l.rstrip('\n').rstrip('\r') for l in open(p, errors='replace')]
    try: a, b, e = L.index('MARK annotation'), L.index('MARK check_types'), L.index('MARK end')
    except ValueError: print('== %s: MARK lines missing' % p); ok = False; continue
    A = L[a + 1:b]; C = L[b + 1:e]
    nu = [x for x in A if re.match(r'^Found \d+ unannotated drivers', x)]; npu = [x for x in A if re.match(r'^Found \d+ partially', x)]
    names = set(x.split()[0] for x in A if x.strip() and not x.startswith('Found'))
    grp, i = [], None
    for k, x in enumerate(C):
        if x.startswith('Group') and 'Slack' in x: i = k + 2; break
    if i is not None:
        for x in C[i:]:
            if not x.strip(): break
            grp.append(x)
    viol = [x for x in C if '(VIOLATED)' in x]; nonaddr = [x for x in viol if not addr.match(x.strip())]
    heads = sorted(set(x.strip() for x in C if x.strip() in ('max slew', 'max capacitance', 'max fanout', 'min pulse width', 'recovery', 'removal')))
    errs = [x for x in L if re.search(r'\[ERROR|Error:', x)]
    ok_c = len(nu) == 1 and nu[0].startswith('Found 238 ') and len(npu) == 1 and npu[0].startswith('Found 0 ') and names == drv and len(grp) == 0 and len(nonaddr) == 0 and len(errs) == 0
    s = '%s: %s; %s; unannotated names equal the 238 classified: %s; delay-check groups violating %d; check headings %s; violators %d (SRAM address pins at 0.04 limit %d, other %d); errors %d -> %s' % (
        p.rsplit('/', 1)[1], nu[0] if nu else 'no count', npu[0] if npu else 'no count', names == drv, len(grp), heads, len(viol), len(viol) - len(nonaddr), len(nonaddr), len(errs), 'ok' if ok_c else 'FAIL')
    print('== ' + s); lines.append(s); ok = ok and ok_c
    for x in (grp + nonaddr + errs)[:10]: print('   ' + x[:160])
open(out, 'w').write('\n'.join(lines) + '\n'); sys.exit(0 if ok else 1)
PY
# ---- (4) evidence + ledger
mkdir -p $E; cp $O/rtl_dout_check.txt $O/xref_2026-10-05.txt $O/check_summary.txt $O/*.tcl $O/*.log $E/; cp $TSV $E/unannotated_classified.tsv; cp $DRV $E/unannotated_drivers.txt
for f in $HOME/scratch/s1520.sh $HOME/scratch/s1520.out $HOME/scratch/s1522.sh; do [ -f $f ] && cp $f $E/; done
SS=$(grep -o 'max_ss_100C_1v60.log: .*' $O/check_summary.txt | grep -o 'violators [0-9]*' | cut -d' ' -f2); FF=$(grep -o 'min_ff_n40C_1v95.log: .*' $O/check_summary.txt | grep -o 'violators [0-9]*' | cut -d' ' -f2)
cat > $E/README.md <<MD
# STA check types and parasitic annotation on the 19 ns signoff database (2026-10-12)

OpenSTA on p63_19ns_eco (final odb and SPEF), same setup as the signoff estimate STA: the corner templates of
docs/evidence/clock_period_eco2_2026-09-30, the SS or FF SRAM estimate library, syn/constraints.sdc, propagated
clocks. Commands: report_parasitic_annotation -report_unannotated and report_check_types -recovery -removal
-min_pulse_width -max_slew -max_capacitance -max_fanout -violators, at max_ss_100C_1v60 and min_ff_n40C_1v95
(*.tcl, *.log, check_summary.txt).

## Check types

- Recovery, removal, min pulse width, max capacitance and max fanout: 0 violators at both corners.
- Max slew: $SS violators at max_ss and $FF at min_ff, all SRAM addr0/addr1 pins against the vendor 0.04 ns limit
  (W-SLEW; the project target is 0.077 ns at max_ss, met with worst 0.0739 ns in docs/evidence/eco_19ns_2026-10-08).

## 238 unannotated drivers, all without a timing path

| drivers | count | why they have no parasitics |
|---|---|---|
| clkload* outputs | 106 | CTS dummy loads: the output pin is in no net of the final DEF |
| tie cells (sky130_fd_sc_hd__conb_1) | 44 | constant drivers: no switching, no timing path (pins per driver in unannotated_classified.tsv) |
| SRAM dout0[0..7] | 88 | 11 macros x 8 bits; port 0 is write-only in this design and reads use dout1, so dout0 is in no net |

0 partially unannotated drivers at both corners; the list of 238 names is the same at both corners and equals
unannotated_drivers.txt. Per-driver master and net status: unannotated_classified.tsv (from the final DEF, s1520.sh).
RTL proof that no logic reads port 0: rtl_dout_check.txt. The 2026-10-05 SDF gate-level README counts the same
number, 88 implicit _NC nets on SRAM dout pins: xref_2026-10-05.txt.
MD
( cd $E && find . -type f -not -name MANIFEST.sha256 | LC_ALL=C sort | xargs sha256sum > MANIFEST.sha256 ); echo "== $E: $(find $E -type f | wc -l) files, $(du -sh $E | cut -f1)"
[ "$(find $E -type f -size +5M | wc -l)" = 0 ] || { echo "STOP: file over 5 MB (nothing committed; to retry: rm -rf $E $O)"; exit 1; }
git add -f $E; N=$(git diff --cached --name-only | wc -l); F=$(find $E -type f | wc -l); OUT=$(git diff --cached --name-only | grep -vc "^$E/")
[ "$N" = "$F" ] && [ "$OUT" = 0 ] || { echo "STOP: staged $N of $F files ($OUT outside); run: git reset -q; nothing committed"; exit 1; }
git commit -q -m "Add evidence for the STA check types and parasitic annotation of the 19 ns signoff database" || { echo "STOP: evidence commit failed"; exit 1; }
EC=$(git rev-parse --short HEAD)
R="p63_19ns_eco at max_ss and min_ff: recovery and removal and min pulse width and max cap and max fanout 0 violators; max slew only SRAM address pins at the vendor 0.04 ns limit ($SS at max_ss and $FF at min_ff); 238 unannotated drivers = 106 clkload outputs with no net + 44 tie cells + 88 SRAM dout0 pins (port 0 write-only; reads use dout1); 0 partially unannotated"
case "$R" in *,*) echo "STOP: comma in ledger text"; exit 1;; esac
echo "2026-10-12,$R,$E/MANIFEST.sha256,$EC,$(sha256sum $E/MANIFEST.sha256 | cut -d' ' -f1),77bbe95,p63_19ns_eco" >> $L
git add $L && git commit -q -m "Add evidence ledger row for the STA check types and parasitic annotation of the 19 ns signoff database" || { echo "STOP: ledger commit failed"; exit 1; }
echo "== commits:"; git log --oneline -3; echo "== ledger last row fields: $(tail -n 1 $L | awk -F, '{print NF}'); status $(git status --porcelain | wc -l)"
( cd $E && sha256sum -c --quiet MANIFEST.sha256 ) && echo "== MANIFEST verifies; tracked $(git ls-files $E | wc -l)"; echo "== END step 1522 (not pushed)"
