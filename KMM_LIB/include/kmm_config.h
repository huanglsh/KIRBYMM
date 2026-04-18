#ifndef KIRBY_CONFIG_H
#define KIRBY_CONFIG_H

// Allow C++ users to include this header file in their source code. However,
// we make the extern "C" conditional on whether we're using a C++ compiler,
// since regular C compilers don't understand the extern "C" construct.
#ifdef __cplusplus
extern "C" {
#endif

#if defined(KIRBY_ARCH_APPLE)
#define GEMM_SIMD_ALIGN_SIZE 128
#define SGEMM_MC 512
#define SGEMM_NC 1024
#define SGEMM_KC 4096
#define SGEMM_MR 32
#define SGEMM_NR 32
#elif defined(KIRBY_ARCH_BISHENG)
#define GEMM_SIMD_ALIGN_SIZE 128
#define SGEMM_MC 128
#define SGEMM_NC 4096
#define SGEMM_KC 512
#define SGEMM_MR 32
#define SGEMM_NR 32

#endif

#if defined(KIRBY_ARCH_APPLE)
#define KMM_MICRO_KERNEL kmm_sgemm_asm_2x2_sme_sme2
#elif defined(KIRBY_ARCH_BISHENG)
#define KMM_MICRO_KERNEL kmm_sgemm_asm_2x2_sme
#endif

// End extern "C" construct block.
#ifdef __cplusplus
}
#endif

#endif

