#!/bin/bash

SCRIPT_DIR="$(realpath "$(dirname "$0")")"
STEAM_DIR="$HOME/.steam/root"
STEAMRT_DIR="$STEAM_DIR/steamrt64"

export LD_LIBRARY_PATH="$LD_LIBRARY_PATH:$STEAMRT_DIR:$STEAMRT_DIR/extra"

"$SCRIPT_DIR/SLSsteamclient" $@
