#!/bin/bash
# replay_s2b.sh v3 (2026-11-03): the s2b ECO of 10-29 (pass 5 strike 2b) on a flow run of config_final_t1550.json, then
# the resume, from repo paths only. As-run record: p119h_v1.sh in this folder (machine-local paths, kept as it ran).
# v3 (from v2): in tier 2 a count line different from 10-29 is a warning, not a stop.
# Usage: bash scripts/eco/p119_t1550/replay_s2b.sh FLOW_RUN_DIR ECO_OUT_DIR NEW_TAG LIBS_REF
#   LIBS_REF: sky130A/libs.ref of open_pdks 0fe599b2 (volare). REPLAY_CHECK_ONLY=1 stops after the checks.
#   scripts/env_check.sh runs first (tools, PDK, requirements.lock); REPLAY_SKIP_ENV_CHECK=1 skips it.
#   REPLAY_ORIG_DEF / REPLAY_ORIG_GUIDE: the 10-29 step-43 mnist_cnn_top.def and after_grt.guide (sha-checked);
#   without them the DEF and guide are not compared. REPLAY_ROOT overrides the repo root (tests).
# Midpoint tiers (ECO input = detailed-routing state_in odb, the step-43 output):
#   tier 1: odb sha = 766918bb6af7921f, or step-43 DEF byte-identical to the 10-29 DEF (strip list: none; neither
#           the 10-29 DEF nor the guide has a date or tool line). A different ECO summary then stops (rc 7).
#   tier 2: neither, and all 436 name rows match; logged with the DEF diff line count. A count line different from
#           436 rows, 52390 insts, 23885 nets and a different ECO summary are warnings; the run goes on to the final check.
#   stop:   a name row differs (rc 4); tier 1 with a different count line (rc 5).
# The tier only decides whether the ECO runs; the final match rule judges the result. Route guides are compared and
#   logged, not used for the tier. Tier written to ECO_OUT_DIR_check/tier.txt.
# Exit: 0 done (or checks passed with REPLAY_CHECK_ONLY=1); 2 usage, paths or manifest; 4 names differ; 5 tier 1, counts differ;
#   3 ECO failed; 7 tier 1 and ECO summary differs from 10-29; 6 resume has no final metrics.
set -u
say() { echo "replay: $*"; }
ER=$(cd "$(dirname "$0")/../../.." && pwd)
if [ "${REPLAY_SKIP_ENV_CHECK:-0}" != 1 ]; then
  bash "$ER/scripts/env_check.sh" > /dev/null 2>&1 || { say "scripts/env_check.sh failed: a tool, the PDK or a Python package differs from the s2b record (run it to see which; REPLAY_SKIP_ENV_CHECK=1 skips)"; exit 2; }
fi
[ $# -eq 4 ] || { echo "usage: replay_s2b.sh FLOW_RUN_DIR ECO_OUT_DIR NEW_TAG LIBS_REF"; exit 2; }
RUN=$(readlink -f "$1"); OUT=$(readlink -f -m "$2"); TAG=$3; CK=${OUT}_check
TT=$(readlink -f -m "$4")/sky130_fd_sc_hd/lib/sky130_fd_sc_hd__tt_025C_1v80.lib
ORIG=766918bb6af7921f; ODEF=7d93f7a7c583f64e; OGUIDE=f54648826322575c
OD=${REPLAY_ORIG_DEF:+$(readlink -f "$REPLAY_ORIG_DEF")}; OG=${REPLAY_ORIG_GUIDE:+$(readlink -f "$REPLAY_ORIG_GUIDE")}
P=$(cd "$(dirname "$0")" && pwd); ROOT=${REPLAY_ROOT:-$(cd "$P/../../.." && pwd)}; cd "$ROOT" || exit 2
[ -s "$TT" ] || { say "STOP no liberty $TT"; exit 2; }
for x in "$OUT" "$CK" "pnr/openlane/runs/$TAG"; do [ -e "$x" ] && { say "STOP $x exists"; exit 2; }; done
if [ -n "$OD" ]; then g=$(sha256sum "$OD" 2>/dev/null | cut -c1-16); [ "$g" = "$ODEF" ] || { say "STOP REPLAY_ORIG_DEF sha ${g:-missing}, want $ODEF"; exit 2; }; fi
if [ -n "$OG" ]; then g=$(sha256sum "$OG" 2>/dev/null | cut -c1-16); [ "$g" = "$OGUIDE" ] || { say "STOP REPLAY_ORIG_GUIDE sha ${g:-missing}, want $OGUIDE"; exit 2; }; fi
bad=0; nf=0
while IFS=$'\t' read -r path sha rest; do
  case $path in path|'') continue;; */*) f=$ROOT/$path;; *) f=$P/$path;; esac
  got=$(sha256sum "$f" 2>/dev/null | cut -c1-16); nf=$((nf + 1))
  [ "$got" = "$sha" ] || { say "manifest: $path sha ${got:-missing}, want $sha"; bad=1; }
done < "$P/MANIFEST.tsv"
[ $bad = 0 ] || { say "STOP manifest"; exit 2; }; say "manifest: $nf files match"
D=$(ls -d "$RUN"/*-openroad-detailedrouting 2>/dev/null | head -1)
[ -f "$D/state_in.json" ] || { say "STOP no detailed-routing step in $RUN"; exit 2; }
IN=$(python3 -c "import json,sys;print(json.load(open(sys.argv[1]))['odb'])" "$D/state_in.json")
DEF=$(python3 -c "import json,sys;print(json.load(open(sys.argv[1])).get('def') or '')" "$D/state_in.json")
GD=$(dirname "$IN")/after_grt.guide
sha=$(sha256sum "$IN" | cut -c1-16); say "ECO input $IN sha $sha (10-29: $ORIG)"
mkdir -p "$CK" || exit 2
DN_ODB=$IN DN_PASS4=$P/pass4.tsv DN_SWAPS=$P/swaps.txt DN_L2B=$P/list_2b.tsv DN_OUT=$CK/names.tsv \
  openroad -no_init -no_splash -exit "$P/dump_names.tcl" > "$CK/dump.log" 2>&1 < /dev/null
dn=$(grep '^DN ' "$CK/dump.log"); say "names now:   $dn"; say "names 10-29: $(cat "$P/dn_expected.txt")"
[ -s "$CK/names.tsv" ] || { say "STOP names dump empty, see $CK/dump.log"; exit 4; }
if cmp -s "$CK/names.tsv" "$P/names_expected.tsv"; then say "names: all $(grep -c . "$P/names_expected.tsv") rows match"
else diff "$P/names_expected.tsv" "$CK/names.tsv" > "$CK/names.diff"
  say "STOP names: $(grep -c '^<' "$CK/names.diff") rows differ, nothing applied; first lines:"; head -n 6 "$CK/names.diff"; exit 4; fi
defeq=no; ddiff=-
[ -z "$OD" ] && say "DEF: not compared (REPLAY_ORIG_DEF not set)"
if [ -n "$OD" ]; then
  if [ -s "$DEF" ]; then
    hd() { sed -n '1,/^COMPONENTS/p' "$1" | grep -v -E '^(ROW|TRACKS) '; }
    say "DEF header lines differing (to COMPONENTS, ROW/TRACKS left out): $(diff <(hd "$OD") <(hd "$DEF") | grep -c '^[<>]')"
    diff <(hd "$OD") <(hd "$DEF") | head -n 6
    say "DEF strip list: none (no date or tool line in the 10-29 DEF)"
    if cmp -s "$OD" "$DEF"; then defeq=yes; ddiff=0; say "DEF: byte-identical to the 10-29 step-43 DEF"
    else ddiff=$(timeout 600 diff "$OD" "$DEF" | grep -c '^[<>]'); say "DEF: differs, $ddiff diff lines ($DEF sha $(sha256sum "$DEF" | cut -c1-16))"; fi
  else say "DEF: rebuilt step-43 DEF missing ($DEF), not compared"; fi
fi
if [ -n "$OG" ]; then
  if [ -s "$GD" ]; then if cmp -s "$OG" "$GD"; then say "guides: identical"; else say "guides: differ ($(timeout 600 diff "$OG" "$GD" | grep -c '^[<>]') diff lines)"; fi
  else say "guides: rebuilt $GD missing"; fi
else say "guides: not compared (REPLAY_ORIG_GUIDE not set)"; fi
if [ "$sha" = "$ORIG" ]; then tier=1; why="odb sha equal"
elif [ $defeq = yes ]; then tier=1; why="odb sha differs, step-43 DEF byte-identical"
else tier=2; why="odb sha differs, DEF diff lines $ddiff, all 436 names present"; fi
cnt=equal; [ "$dn" = "$(cat "$P/dn_expected.txt")" ] || cnt=differs
echo "tier $tier: $why; count line $cnt" > "$CK/tier.txt"; say "midpoint tier $tier: $why; count line $cnt"
if [ $cnt = differs ] && [ $tier = 1 ]; then say "STOP tier 1 and the count line differs; nothing applied"; exit 5; fi
[ $cnt = differs ] && say "warning: tier 2, count line differs from 10-29; going on to the ECO and the final check"
[ "${REPLAY_CHECK_ONLY:-0}" = 1 ] && { say "checks passed, REPLAY_CHECK_ONLY=1, stop"; exit 0; }
env ECO_THREADS=4 ECO_LIB=$TT ECO_SPLIT_TCL=$ROOT/scripts/eco/split_fanout.tcl ECO_SLEW_TCL=$P/slew_insert.tcl \
  ECO_SLEW_REAL=$ROOT/scripts/eco/slew_buffers.tcl ECO_SLEW_TSV=$P/pass4.tsv ECO_SWAPS="$(cat "$P/swaps.txt")" \
  ECO_INSERT=$ROOT/scripts/eco/insert.tcl ECO_FAIL=$P/list_2b.tsv ECO_NADDR=121 ECO_NCLK=0 ECO_LOOPS=4 \
  bash scripts/eco/antenna_post_route.sh "$RUN" "$OUT" > "$CK/eco.out" 2>&1; r=$?
say "eco rc $r"
{ [ $r = 0 ] && [ -s "$OUT/state_eco.json" ]; } || { say "STOP ECO failed, see $CK/eco.out"; exit 3; }
n=0
while IFS= read -r want; do
  if grep -qxF "ECO: $want" "$OUT/eco.log"; then say "same as 10-29: $want"; else say "differs from 10-29: $want"; n=$((n + 1)); fi
done <<'LINES'
split: 0 buffers inserted
slew buffers 95 (sram 65, net 3, sramclk 5, driver swaps 22)
strike2 inserted addr 121 clk1 0
slew_insert: sfk 216 after insert (addr 121 clk1 0)
swaps done (193 cells, split buffers 216, incremental GRT 0)
done antenna 0
LINES
say "summary lines differing from 10-29: $n"; echo "eco summary lines differing: $n" >> "$CK/tier.txt"
if [ $n -gt 0 ] && [ $tier = 1 ]; then say "STOP tier 1 and the ECO summary differs from 10-29; no resume"; exit 7; fi
[ $n -gt 0 ] && say "warning: tier 2, summary differs; going on to the resume and the final check"
RUN_FLOW_CONFIG=$ROOT/pnr/openlane/config_final_t1550.json bash scripts/run_flow.sh "$TAG" --from Odb.RemoveRoutingObstructions \
  -i "$OUT/state_eco.json" > "$CK/resume.out" 2>&1; rc=$?
F=pnr/openlane/runs/$TAG/final/metrics.json
say "resume rc $rc final $([ -s "$F" ] && echo yes || echo no)"
[ -s "$F" ] || exit 6
say "done"
