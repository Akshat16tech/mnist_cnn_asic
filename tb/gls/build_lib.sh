# Builds the two gate-level cell libraries from the PDK file and checks every sha256.
# tied.diff ties the delayed $setuphold nets to the pins; split.diff splits the dfstp $recrem.
set -u
cd "$(dirname "$0")" || exit 1; . ./env.sh
L=$OUT/lib; mkdir -p "$OUT"; mkdir "$L" || exit 1
ck(){ echo "$1  $2" | sha256sum -c - || exit 1; }
ck fbf3b406a2ee7b47e4d28ab3f2ebf80e2a755a316fe8fb1f4b1873f71b563f3b "$V/sky130_fd_sc_hd.v"
patch -s -o "$L/sky130_fd_sc_hd_tied.v" "$V/sky130_fd_sc_hd.v" tied.diff || exit 1
ck 6c68afad4c6cabe9d64df9cf21ba6bf2e76f9b4bfa0824594bcc4b340564b684 "$L/sky130_fd_sc_hd_tied.v"
patch -s -o "$L/sky130_fd_sc_hd_tied_gls.v" "$L/sky130_fd_sc_hd_tied.v" split.diff || exit 1
ck a3c1700bff5bf96536adac5d0eec45112972ca7cffd297661ea9a836b9f5766d "$L/sky130_fd_sc_hd_tied_gls.v"
