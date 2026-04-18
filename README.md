# KirbyMM

A high-performance GEMM framework for ARMv9 SME/SME2. Our paper, "KirbyMM: Outer-Product Based Matrix Multiplication on ARMv9 Processor," has been accepted by the Design, Automation and Test in Europe Conference (DATE) 2026 as a Best Paper Candidate. We has been evaluated on Apple M4 Pro and LX2 prototype CPU.

## Quick Start

```bash
# 1) enter project root
cd KirbyMM

# 2) load env defaults
source ./source.sh

# 3) build library + test binary
make -C KMM_LIB clean && make -C KMM_LIB -j
make -C test clean && make -C test -j

# 4) run one smoke test
cd ./test
./test_kmm_sgemm.x 2048 2048 2048
#                     M    N    K
# M: rows of A and C, N: columns of B and C, K: reduction dimension
```
our
You can also check argument usage via:

```bash
./test_kmm_sgemm.x --help
```

## Benchmark Script

```bash
cd test
bash ./run_kmm_sgemm.sh
```

Optional benchmark range overrides:

```bash
K_START=128 K_END=4096 K_BLOCKSIZE=128 bash ./run_kmm_sgemm.sh
```

## Environment Variables

- `KIRBY_ARCH`: `apple` (default) or `bisheng`
- `KIRBY_USE_BLAS`: `true` (default) or `false`
- `COMPILER_OPT_LEVEL`: `O0` / `O1` / `O2` / `O3` (default `O3`)

Example:

```bash
KIRBY_ARCH=apple KIRBY_USE_BLAS=true COMPILER_OPT_LEVEL=O3 source ./source.sh
```

## Project Layout

- `KMM_LIB/`: library source, kernels, and make includes
- `test/`: correctness/performance executable and run script
- `KMM_LIB/makefile` and `test/makefile`: build entry points
- `source.sh`: environment setup for build profiles

## Platform

![Platform](./Figs/Platform.png)

## Performance

![Performance](./Figs/Performance.png)
