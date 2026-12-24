#!/bin/bash

ARCH="$(uname -m)"
export STEAM_DIR="$HOME/.steam/root"

if [ "$ARCH" == "x86_64" ]; then
	STEAMRT_DIR="$STEAM_DIR/steamrt64"
elif [ "$ARCH" == "aarch64" ]; then
	STEAMRT_DIR="$STEAM_DIR/steamrtarm64"
else
	echo "Unsupported arch $ARCH!"
	exit 1
fi

export LD_LIBRARY_PATH="$LD_LIBRARY_PATH:$STEAMRT_DIR"
