#!/bin/bash
set -euo pipefail

SCRIPT_DIR=$(cd "$(dirname "$0")" && pwd)
ROOT_DIR=$(cd "$SCRIPT_DIR/.." && pwd)

source "$ROOT_DIR/source.sh"

cd "$SCRIPT_DIR" || exit 1

if [[ ! -x "./test_kmm_sgemm.x" ]]; then
    echo "test_kmm_sgemm.x not found, building project first..."
    bash "$ROOT_DIR/build.sh"
fi

if [[ ! -x "./test_kmm_sgemm.x" ]]; then
    echo "Error: test_kmm_sgemm.x still missing after build." >&2
    exit 1
fi

k_start=${K_START:-64}
k_end=${K_END:-4096}
k_blocksize=${K_BLOCKSIZE:-64}
echo "run_test=["
echo -e "%m\t%n\t%k\t%GFLOPS"
for (( k=k_start; k<=k_end; k+=k_blocksize ))
do
    ./test_kmm_sgemm.x $k $k $k
done
echo "];"

