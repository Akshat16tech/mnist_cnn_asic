#!/usr/bin/env bash
# run_unit_tests.sh DIR...  runs `make` in each cocotb folder and checks its TESTS= summary line.
# A folder fails if make fails, if it prints no TESTS= line, or if FAIL is above 0 (VERIFICATION.md, rules).
set -u  # no set -e: a failed folder is recorded and the rest still run
fail=0
for d in "$@"; do
  if [ ! -f "$d/Makefile" ]; then echo "FAIL $d: no Makefile"; fail=1; continue; fi
  ( cd "$d" && make > ci_make.log 2>&1 ); rc=$?
  line=$(grep -E 'TESTS=[0-9]+ PASS=[0-9]+ FAIL=[0-9]+' "$d/ci_make.log" | tail -1 | grep -oE 'TESTS=[0-9]+ PASS=[0-9]+ FAIL=[0-9]+ SKIP=[0-9]+')
  if [ -z "$line" ]; then echo "FAIL $d: make rc $rc, no TESTS= line"; tail -20 "$d/ci_make.log"; fail=1; continue; fi
  ns=$(grep -c 'SHADOW MISMATCH' "$d/ci_make.log")
  if [ "$ns" -ne 0 ]; then echo "FAIL $d: $ns SHADOW MISMATCH lines"; grep -m5 'SHADOW MISMATCH' "$d/ci_make.log"; fail=1; continue; fi
  nf=$(echo "$line" | sed -E 's/.*FAIL=([0-9]+).*/\1/')
  if [ "$rc" -ne 0 ] || [ "$nf" -ne 0 ]; then echo "FAIL $d: make rc $rc, $line"; tail -40 "$d/ci_make.log"; fail=1; else echo "ok   $d: $line"; fi
done
exit $fail
