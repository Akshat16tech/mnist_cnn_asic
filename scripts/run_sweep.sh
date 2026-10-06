#!/bin/bash
# Retired. This sweep rewrote pnr/openlane/config.json and syn/constraints.sdc in place and ran
# OpenLane without the Magic pin (D-062). For a sweep point, copy the config, edit the copy and run
# RUN_FLOW_CONFIG=<copy> scripts/run_flow.sh RUN_TAG. The old script is in git history (cf075ed).
echo "run_sweep.sh is retired: use RUN_FLOW_CONFIG=<config copy> scripts/run_flow.sh RUN_TAG (D-062)" >&2
exit 1
