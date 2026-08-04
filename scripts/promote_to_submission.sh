#!/usr/bin/env bash
set -euo pipefail

if [ $# -ne 1 ]; then
  echo "usage: $0 <path-to-source-gds>"
  exit 1
fi

SRC="$1"
DEST="submission/mnist_cnn_top.gds"

[ -f "$SRC" ] || { echo "source not found: $SRC"; exit 1; }

cp "$SRC" "$DEST"

SRC_HASH=$(sha256sum "$SRC" | awk '{print $1}')
DEST_HASH=$(sha256sum "$DEST" | awk '{print $1}')

if [ "$SRC_HASH" != "$DEST_HASH" ]; then
  echo "COPY VERIFICATION FAILED: hashes differ"
  exit 1
fi

{
  echo "source_run: $SRC"
  echo "sha256: $DEST_HASH"
  echo "promoted_at: $(date -Iseconds)"
  if git rev-parse HEAD >/dev/null 2>&1; then
    echo "git_commit: $(git rev-parse HEAD)"
  else
    echo "git_commit: n/a"
  fi
} > submission/PROVENANCE.txt

echo "promoted: $SRC -> $DEST"
echo "sha256:   $DEST_HASH"
echo "provenance written to submission/PROVENANCE.txt"
