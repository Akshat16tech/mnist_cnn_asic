#!/bin/bash
# Yosys entry point for the signed-off flow (OpenLane 2.3.10, open_pdks 0fe599b2).
# OpenLane runs synthesis as `yosys -y <script.py>`. Those calls run Yosys 0.46 (git sha1 e97731b9) inside the
# openlane2 2.3.10 image, pinned by digest so a re-pushed tag cannot change the tool. Every other call runs the
# native Yosys given by YOSYS_NATIVE (default /usr/local/bin/yosys.orig).
# Install once, as root, after moving the native binary to /usr/local/bin/yosys.orig:
#   install -m 755 env/yosys_docker_wrapper.sh /usr/local/bin/yosys
# Only paths under $HOME, plus YOSYS_EXTRA_MOUNT if set, are visible inside the container.
# scripts/reproduce_19ns.sh stops before the flow unless `yosys -y` reports Yosys 0.46 (git sha1 e97731b9).
set -u  # no set -e: both paths end in exec, and the exit status of Yosys is passed on
IMAGE=ghcr.io/efabless/openlane2@sha256:37c3bd4ea0534a276cb2deb88d601044857bad2807b9bc5b36efe9d02c62624e
if [ "${1:-}" = "-y" ]; then
    M=(-v "$HOME:$HOME")
    [ -n "${YOSYS_EXTRA_MOUNT:-}" ] && M+=(-v "$YOSYS_EXTRA_MOUNT:$YOSYS_EXTRA_MOUNT")
    exec docker run --rm -u "$(id -u):$(id -g)" "${M[@]}" "$IMAGE" yosys "$@"
fi
exec "${YOSYS_NATIVE:-/usr/local/bin/yosys.orig}" "$@"
