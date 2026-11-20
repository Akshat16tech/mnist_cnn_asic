# shellcheck shell=bash
# Magic version pin for OpenLane 2.3.10 (D-062). Sourced by run_flow.sh.
# OpenLane 2.3.10 is built against Magic 8.3.489 (rev 0c36365). Magic 8.3.606 and later parse FIXED_BBOX
# in lambda, so OpenLane's read.tcl and mag_gds.tcl double macro and die boundaries and misplace flipped macros.
MAGIC_PIN_VERSION=8.3.489
MAGIC_PIN_BIN=${MAGIC_PIN_BIN:-$HOME/tools/magic-8.3.489/bin}
export PATH="$MAGIC_PIN_BIN:$PATH"
if [ "$(magic --version 2>/dev/null)" != "$MAGIC_PIN_VERSION" ]; then
  echo "REFUSED: magic on PATH is '$(magic --version 2>/dev/null)' ($(command -v magic)), need $MAGIC_PIN_VERSION from $MAGIC_PIN_BIN (D-062)" >&2
  return 1 2>/dev/null || exit 1
fi
echo "magic pin: $(command -v magic) $(magic --version)"
