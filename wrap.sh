#!/bin/bash

SCRIPT_DIR="$(realpath "$(dirname "$0")")"
STEAM_DIR="$HOME/.steam/root"
STEAMRT_DIR="$STEAM_DIR/steamrt64"

cd "$STEAM_DIR"

export LD_AUDIT="/home/acesls/Documents/Code/C++/SLSsteam/bin/SLSsteam.so"

"$STEAMRT_DIR/pv-runtime/steam-runtime-steamrt/pressure-vessel/libexec/steam-runtime-tools-0/srt-client-container" \
--pv-option=--terminate-idle-timeout=120 \
--pv-option=--terminate-timeout=2 \
-- "$SCRIPT_DIR/run.sh" $@ 2> /dev/null
