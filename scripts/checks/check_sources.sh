#!/usr/bin/env bash
set -euo pipefail
REPO="$(git rev-parse --show-toplevel)"
CFG="$REPO/pnr/openlane/config_final_t1550.json"
FAIL=0
echo "check_sources: checking source provenance"
OUTSIDE=$(python3 - "$CFG" "$REPO" <<'PY'
import json, sys, os
cfg, repo = sys.argv[1], os.path.realpath(sys.argv[2])
d = json.load(open(cfg))
keys = ("VERILOG_FILES","EXTRA_LEFS","EXTRA_GDS_FILES","EXTRA_LIBS",
        "EXTRA_VERILOG_MODELS","MACRO_PLACEMENT_CFG","FP_PDN_CFG")
for k in keys:
    v = d.get(k)
    if v is None: continue
    for f in (v if isinstance(v, list) else [v]):
        if not isinstance(f, str): continue
        p = os.path.realpath(os.path.expanduser(f))
        if not p.startswith(repo): print(f"{k}: {f}")
PY
)
if [ -n "$OUTSIDE" ]; then
  echo "FAIL: tool inputs resolve OUTSIDE the repo:"; echo "$OUTSIDE" | sed 's/^/    /'; FAIL=1
else echo "  ok: all configured inputs resolve inside $REPO"; fi
if ! git -C "$REPO" diff --quiet || ! git -C "$REPO" diff --cached --quiet; then
  echo "FAIL: working tree is dirty"; git -C "$REPO" status --short | head -20 | sed 's/^/    /'; FAIL=1
else echo "  ok: working tree clean"; fi
if [ "$FAIL" -eq 0 ]; then
  C=$(git -C "$REPO" rev-parse HEAD); T=$(git -C "$REPO" describe --tags --always)
  echo "$C" > "$REPO/docs/CANONICAL_COMMIT"
  echo "PASS  commit=${C:0:12}  tag=$T"; exit 0
fi
echo "check_sources: provenance check failed, signoff blocked"; exit 1
