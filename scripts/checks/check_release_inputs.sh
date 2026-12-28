#!/usr/bin/env bash
# Checks that every file a signoff report read is still the file of this release. Run in the repo root, with the two run folders present.
# Usage: bash scripts/checks/check_release_inputs.sh [TSV]   exits 1 on any difference, on a missing file and on an empty table
# no set -e: every row is compared before the exit code is set
set -u
tsv=${1:-docs/release/check_inputs.tsv}
fail=0; n=0
while IFS=$'\t' read -r name file want how; do
  if [ "$name" = check ]; then continue; fi
  n=$((n + 1)); got=$(sha256sum "$file" 2>/dev/null | cut -c1-16)
  if [ "$got" = "$want" ]; then echo "ok   $name ($how)"
  else echo "FAIL $name $file want $want got ${got:-missing}"; fail=1; fi
done < "$tsv"
echo "checked $n inputs"
if [ "$n" = 0 ]; then exit 1; fi
exit $fail
