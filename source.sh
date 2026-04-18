#!/bin/bash

if [ -n "${BASH_SOURCE[0]-}" ]; then
	KIRBY_SOURCE_PATH="${BASH_SOURCE[0]}"
elif [ -n "${ZSH_VERSION-}" ]; then
	KIRBY_SOURCE_PATH="${(%):-%N}"
else
	KIRBY_SOURCE_PATH="$0"
fi

KIRBY_SOURCE_DIR=$(cd "$(dirname "$KIRBY_SOURCE_PATH")" && pwd)
export KIRBY_ROOT_DIR="$KIRBY_SOURCE_DIR"
export KIRBY_DIR="$KIRBY_SOURCE_DIR/KMM_LIB"
echo "KIRBY_ROOT_DIR = $KIRBY_ROOT_DIR"
echo "KIRBY_DIR = $KIRBY_DIR"

# Target toolchain/architecture profile: apple | bisheng
export KIRBY_ARCH=${KIRBY_ARCH:-apple}
echo "KIRBY_ARCH = $KIRBY_ARCH"

# Optimization Level (O0, O1, O2, O3)
export COMPILER_OPT_LEVEL=${COMPILER_OPT_LEVEL:-O3}
echo "COMPILER_OPT_LEVEL = $COMPILER_OPT_LEVEL"
