# Read-only checks on the s2b record for ledger rows L3 to S4. Run from the repo root: bash ledger_checks.sh OUTDIR
set -u
O=${1:?outdir}; R=pnr/openlane/runs; S=$R/p119_final_t1550_s2b; P=$R/p119_final_t1550
NL=$S/final/nl/mnist_cnn_top.nl.v; FS=$S/final/sdc/mnist_cnn_top.sdc; SS=syn/constraints_t1550.sdc; PS=syn/constraints_pnr_t1550.sdc
DEF=$S/final/def/mnist_cnn_top.def; RPT=$S/11-openroad-stapostpnr/min_ff_n40C_1v95/checks.rpt; T=$S/04-odb-reportdisconnectedpins/full_disconnected_pins_table.txt
echo "== inputs"; for f in $NL $FS $SS $PS $DEF $RPT $T; do echo "$(sha256sum $f | cut -c1-16) $f"; done
echo "== L3 requantizer shift"; grep -nE '\bproduct\b|scaled_full' rtl/control/fsm_controller.v | head -n 12
echo "== L12 bias_rom.v"; sed -n '17,30p' rtl/memory/bias_rom.v
echo "== L17 SRAM model edge blocks"; sed -n '108,131p' rtl/sram_models/sky130_sram_1kbyte_1rw1r_8x1024_8.v
LOGS=$( { find $S $P -name '*.log' -path '*-openroad-sta*'; find $S $P -maxdepth 3 -name '*.log' -path '*sta*'; } 2>/dev/null | sort -u )
PHYS='module sky130_(fd|ef)_sc_hd__(fill|decap|tapvpwr|tapvpwrvgnd|diode)'
echo "== C1 STA logs $(echo "$LOGS" | grep -c .), with not found $(echo "$LOGS" | xargs -r grep -il 'not found' | wc -l), other than physical-only modules $(echo "$LOGS" | xargs -r grep -ih 'not found' | grep -vicE "$PHYS")"
echo "== C7 final SDC exceptions"; grep -nA2 set_false_path $FS
echo "== C11 non-comment lines that differ, signoff vs PnR SDC"; diff $SS $PS | grep '^[<>]' | grep -v '^[<>] *#'
for f in $PS $FS; do echo "commands in $f: $(grep -oE '^[a-z_]+' $f | sort | uniq -c | sort -rn | awk '{printf "%s %s, ", $2, $1}')"; done
echo "== C15 config and resolved"; grep -oE '"(CLOCK_PERIOD|CLOCK_PORT|PNR_SDC_FILE|SIGNOFF_SDC_FILE)": *[^,}]*' pnr/openlane/config_final_t1550.json $P/resolved.json
echo "== L19 S4 disconnected column"; D=$(awk -F'│' 'NF>5 {print $6}' $T | grep -oE '[a-z_0-9]+(\[[0-9]+\]|…)')
echo "entries $(echo "$D" | grep -c .), starting with do $(echo "$D" | grep -c '^do'), other $(echo "$D" | grep -vc '^do')"
grep -nE 'dout0' rtl/memory/*.v
echo "== final SDC limits"; grep -n 'set_max_transition\|set_max_fanout' $FS $SS $PS
python3 -I - $NL $DEF $RPT $O/x1_drivers.tsv <<'EOF'
import re, sys, collections
nlf, deff, rpt, out = sys.argv[1:5]
inst = {}
for m in re.finditer(r'(?ms)^\s*(sky130\w+)\s+(\\\S+|\S+)\s*\(', open(nlf).read()):
    inst[m.group(2).lstrip('\\')] = m.group(1).replace('sky130_fd_sc_hd__', '')
d = open(deff).read(); sec = d[d.index('\nNETS '):d.index('END NETS')]; conn = set(); tot = bad = 0
for blk in sec.split(';')[1:]:
    if not blk.strip().startswith('-'):
        continue
    tot += 1; cs = re.findall(r'\(\s*(\S+)\s+(\S+)\s*\)', blk.split('+')[0])
    for a, p in cs:
        conn.add((a.replace('\\', ''), p.replace('\\', '')))
    if len(cs) >= 2 and not re.search(r'\+\s*(ROUTED|FIXED|COVER|NOSHIELD)', blk):
        bad += 1
print('== R1 DEF nets', tot, 'unrouted with 2+ connections', bad)
t = open(rpt).read(); s = t[t.index('unannotated drivers'):t.index('partially unannotated')]
names = [l.strip() for l in s.split('\n')[1:] if '/' in l]; g = collections.Counter(); hit = 0
with open(out, 'w') as o:
    o.write('driver\tcell\tpin_on_a_def_net\n')
    for x in names:
        i, p = x.replace('\\', '').rsplit('/', 1); c = inst.get(i, 'not_in_netlist'); on = (i, p) in conn; hit += on
        g[(c, re.sub(r'\[\d+\]', '', p))] += 1; o.write('%s\t%s\t%s\n' % (x, c, 'yes' if on else 'no'))
print('== X1 unannotated drivers', len(names), 'pins on a DEF net', hit)
for k, v in g.most_common():
    print('  %4d %s %s' % (v, k[0], k[1]))
EOF
