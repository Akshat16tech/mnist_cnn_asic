#!/usr/bin/env bash
set -uo pipefail

cd "$(dirname "$0")/.."

OUT=review/00_inventory.txt

{
echo "=================================================================="
echo "SECTION 0: PROJECT INVENTORY"
echo "=================================================================="
echo "Date UTC:"
date -u
echo
echo "Hostname:"
hostname
echo
echo "Current directory:"
pwd
echo
echo "Kernel:"
uname -a
echo

echo "=================================================================="
echo "SECTION 1: TOP-LEVEL LS"
echo "=================================================================="
ls -la
echo

echo "=================================================================="
echo "SECTION 2: DIRECTORY MAP, DEPTH 3"
echo "=================================================================="
find . -maxdepth 3 -type d | sort
echo

echo "=================================================================="
echo "SECTION 3: TOTAL FILE COUNT"
echo "=================================================================="
find . -type f | wc -l
echo

echo "=================================================================="
echo "SECTION 4: ALL FILES"
echo "=================================================================="
find . -type f | sort
echo

echo "=================================================================="
echo "SECTION 5: IMPORTANT FILE SIZES"
echo "=================================================================="
find . -type f \
\( \
  -name '*.log' \
  -o -name '*.rpt' \
  -o -name '*.report' \
  -o -name '*.txt' \
  -o -name '*.csv' \
  -o -name '*.json' \
  -o -name '*.tcl' \
  -o -name '*.sdc' \
  -o -name '*.v' \
  -o -name '*.sv' \
  -o -name '*.py' \
  -o -name '*.sh' \
  -o -name 'Makefile' \
  -o -name '*.cfg' \
  -o -name '*.def' \
  -o -name '*.lef' \
  -o -name '*.gds' \
  -o -name '*.gds2' \
  -o -name '*.mag' \
  -o -name '*.cdl' \
  -o -name '*.spice' \
  -o -name '*.spef' \
  -o -name '*.saif' \
  -o -name '*.vcd' \
\) -exec ls -lh {} \; 2>/dev/null | sort -k9
echo

echo "=================================================================="
echo "SECTION 6: GIT STATUS IF AVAILABLE"
echo "=================================================================="
if git rev-parse --show-toplevel >/dev/null 2>&1; then
  echo "Git repo found"
  git rev-parse --show-toplevel
  echo
  echo "Last commit:"
  git log -1 --oneline
  echo
  echo "Git status:"
  git status --short
else
  echo "Not a git repository"
fi
echo

echo "=================================================================="
echo "SECTION 7: RELEVANT ENVIRONMENT VARIABLES"
echo "=================================================================="
env | grep -Ei 'openlane|pdk|sky130|gf180|std_cells|design|yosys|openroad|magic|netgen' | sort || true
echo

echo "=================================================================="
echo "SECTION 8: PDK ROOT CHECK"
echo "=================================================================="
echo "PDK_ROOT=${PDK_ROOT:-UNSET}"
if [ -n "${PDK_ROOT:-}" ]; then
  ls -ld "$PDK_ROOT" 2>/dev/null || echo "PDK_ROOT directory not visible"
  ls -la "$PDK_ROOT" 2>/dev/null || true
else
  echo "PDK_ROOT is unset"
fi
echo

echo "=================================================================="
echo "SECTION 9: TOOL VERSIONS"
echo "=================================================================="
for tool in yosys openroad magic netgen klayout iverilog verilator vvp gtkwave python3 tclsh git make; do
  if command -v "$tool" >/dev/null 2>&1; then
    echo "---- $tool ----"
    "$tool" --version 2>&1 | head -n 3 || "$tool" -version 2>&1 | head -n 3 || true
    echo
  else
    echo "---- $tool ----"
    echo "NOT FOUND"
    echo
  fi
done

echo "=================================================================="
echo "SECTION 10: OPENLANE INSTALLATION SEARCH"
echo "=================================================================="
for d in "$HOME/OpenLane" "$HOME/openlane" /opt/OpenLane /opt/openlane /openlane; do
  if [ -d "$d" ]; then
    echo "Found possible OpenLane directory: $d"
    ls -ld "$d"
    if [ -d "$d/.git" ]; then
      echo "Git HEAD:"
      git -C "$d" log -1 --oneline || true
      echo "Git status:"
      git -C "$d" status --short || true
    fi
    ls -l "$d"/flow.tcl 2>/dev/null || true
    echo
  fi
done
echo

echo "=================================================================="
echo "SECTION 11: MAKEFILE"
echo "=================================================================="
if [ -f Makefile ]; then
  echo "FILE: Makefile"
  ls -lh Makefile
  echo
  head -n 400 Makefile
  echo
  echo "---- Makefile tail ----"
  tail -n 200 Makefile
else
  echo "Makefile not found"
fi
echo

echo "=================================================================="
echo "SECTION 12: SCRIPTS DIRECTORY LIST"
echo "=================================================================="
if [ -d scripts ]; then
  ls -la scripts
else
  echo "scripts directory not found"
fi
echo

echo "=================================================================="
echo "SECTION 13: SYN DIRECTORY LIST"
echo "=================================================================="
if [ -d syn ]; then
  find syn -maxdepth 4 -type f | sort
else
  echo "syn directory not found"
fi
echo

echo "=================================================================="
echo "SECTION 14: PNR DIRECTORY LIST"
echo "=================================================================="
if [ -d pnr ]; then
  find pnr -maxdepth 4 -type f | sort
else
  echo "pnr directory not found"
fi
echo

echo "=================================================================="
echo "SECTION 15: RTL DIRECTORY LIST"
echo "=================================================================="
if [ -d rtl ]; then
  find rtl -maxdepth 4 -type f | sort
else
  echo "rtl directory not found"
fi
echo

echo "=================================================================="
echo "SECTION 16: TESTBENCH DIRECTORY LIST"
echo "=================================================================="
if [ -d tb ]; then
  find tb -maxdepth 4 -type f | sort
else
  echo "tb directory not found"
fi
echo

echo "=================================================================="
echo "SECTION 17: WEIGHTS DIRECTORY LIST"
echo "=================================================================="
if [ -d weights ]; then
  find weights -maxdepth 4 -type f | sort
else
  echo "weights directory not found"
fi
echo

echo "=================================================================="
echo "SECTION 18: DOCS DIRECTORY LIST"
echo "=================================================================="
if [ -d docs ]; then
  find docs -maxdepth 4 -type f | sort
else
  echo "docs directory not found"
fi
echo

echo "=================================================================="
echo "SECTION 19: SIM DIRECTORY LIST"
echo "=================================================================="
if [ -d sim ]; then
  find sim -maxdepth 4 -type f | sort
else
  echo "sim directory not found"
fi
echo

echo "=================================================================="
echo "SECTION 20: SUBMISSION DIRECTORY LIST"
echo "=================================================================="
if [ -d submission ]; then
  find submission -maxdepth 4 -type f | sort
else
  echo "submission directory not found"
fi
echo

} > "$OUT" 2>&1

echo "WROTE: $OUT"
