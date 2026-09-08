OUT=b2_flow.txt; : > $OUT
sec(){ printf '\n\n########## %s ##########\n' "$*" >> $OUT; }
dump(){ if [ -f "$1" ]; then printf '\n----- %s (%s lines) -----\n' "$1" "$(wc -l < "$1")" >> $OUT; head -n "${2:-250}" "$1" >> $OUT; else echo "[MISSING] $1" >> $OUT; fi; }
R=pnr/openlane/runs

sec "A. RUN LEDGER"
ls -lt $R >> $OUT
for d in $R/*/; do
  { echo "=== $d"
    echo "  mtime : $(stat -c %y "$d" 2>/dev/null)"
    echo "  size  : $(du -sh "$d" 2>/dev/null | cut -f1)"
    echo "  steps : $(ls -d "$d"[0-9]*-*/ 2>/dev/null | wc -l)"
    echo "  last  : $(ls -d "$d"[0-9]*-*/ 2>/dev/null | sort -t/ -k4 | tail -1)"
    echo "  final : $(ls "$d"final 2>/dev/null | tr '\n' ' ')"
    echo "  metric: $([ -f "$d"final/metrics.json ] && echo YES || echo NO)"
    echo "  flowlog tail:"; tail -5 "$d"flow.log 2>/dev/null | sed 's/^/    /'
    echo "  errors: $(wc -l < "$d"error.log 2>/dev/null) lines / warnings: $(wc -l < "$d"warning.log 2>/dev/null) lines"
  } >> $OUT
done

sec "B. CANONICAL DESIGNATION"
dump docs/CANONICAL_COMMIT 40
dump docs/RETIRED_CANONICAL.md 80
dump docs/SIGNOFF_MANIFEST.md 200
dump docs/PROVENANCE.md 150
{ echo "--- HEAD ---"; git rev-parse HEAD; git log -1 --format='%H %ad %s' --date=iso; } >> $OUT

sec "C. FINAL METRICS (ALL RUNS, ALL KEYS)"
python3 - >> $OUT 2>&1 <<'PY'
import json,glob,os
fs=sorted(glob.glob("pnr/openlane/runs/*/final/metrics.json"))+["docs/review/14_final_metrics.json"]
for p in fs:
    if not os.path.exists(p): print("[MISSING]",p); continue
    print(f"\n===== {p} ({os.path.getsize(p)} B) =====")
    try:
        m=json.load(open(p))
        for k in sorted(m): print(f"{k} = {m[k]}")
    except Exception as e: print("ERR",e)
PY

sec "D. CONFIG"
dump pnr/openlane/config.json 400
{ echo "--- config variants, byte sizes ---"; ls -la pnr/openlane/config*.json*; 
  echo "--- diff config.json vs .pregrt2 ---"; diff pnr/openlane/config.json.pregrt2 pnr/openlane/config.json; } >> $OUT

sec "E. MACRO VIEWS (DECIDES THE MEMORY QUESTION)"
for f in pnr/openlane/image_buffer.lef pnr/openlane/weight_rom.lef pnr/openlane/feature_buffer.lef; do dump "$f" 400; done
dump pnr/openlane/gen_macro_lef.py 200
dump pnr/openlane/macro_placement.cfg 60
dump pnr/openlane/macro_placement_v2.cfg 60
dump docs/evidence/macro_placement_perimeter_PASSING.cfg 60
dump pnr/openlane/custom_pdn_cfg.tcl 200
{ echo "--- macro GDS sizes ---"; ls -la pnr/openlane/macro_gds/ pnr/openlane/macro_gds_v2/; } >> $OUT

sec "F. POOLING MODULE"
{ echo "--- ls rtl/pooling ---"; ls -la rtl/pooling/
  echo "--- max_pool anywhere ---"; find . -name 'max_pool*' -not -path './archive/*' 2>/dev/null | head -20
  echo "--- max_pool in archive ---"; find ./archive -name 'max_pool*' 2>/dev/null | head -10
  echo "--- instantiations ---"; grep -rn "max_pool" rtl/ | head -20; } >> $OUT

sec "G. DOC INDEX"
wc -l docs/*.md docs/*.txt docs/artifacts/*.md docs/evidence/*.md 2>/dev/null >> $OUT
dump docs/DESIGN_SUMMARY.md 250
dump docs/MACRO_UNCERTAINTY.md 200

sec "H. STALENESS"
{ echo "--- RTL mtimes ---"; ls -la --time-style=long-iso rtl/*/*.v
  echo "--- golden JSON mtimes ---"; ls -la --time-style=long-iso *_golden_full_img0.json docs/rtl_accuracy_10of10.json docs/accuracy_report.json
  echo "--- sdc ---"; ls -la --time-style=long-iso syn/constraints.sdc; } >> $OUT

# ---- second file: RTL + SDC ----
O2=b2_rtl.txt; : > $O2
for f in $(find rtl -name '*.v' -o -name '*.vh' | sort); do
  printf '\n===== FILE: %s (%s lines) =====\n' "$f" "$(wc -l < "$f")" >> $O2; cat "$f" >> $O2; done
printf '\n===== FILE: syn/constraints.sdc =====\n' >> $O2; cat syn/constraints.sdc >> $O2

echo "b2_flow.txt : $(wc -c < b2_flow.txt) B / $(wc -l < b2_flow.txt) lines"
echo "b2_rtl.txt  : $(wc -c < b2_rtl.txt) B / $(wc -l < b2_rtl.txt) lines"
