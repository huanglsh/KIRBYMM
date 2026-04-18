#ifndef KIRBY_SGEMM_KERNEL_H
#define KIRBY_SGEMM_KERNEL_H

#include "kmm_config.h"
#include "arm_sve.h"
#include "arm_sme.h"

// Allow C++ users to include this header file in their source code. However,
// we make the extern "C" conditional on whether we're using a C++ compiler,
// since regular C compilers don't understand the extern "C" construct.
#ifdef __cplusplus
extern "C" {
#endif

typedef unsigned long long dim_t;

#ifdef KIRBY_ARCH_APPLE
__arm_new("za") void kmm_sgemm_asm_2x2_sme_sme2( int k,
        float *a,
        float *b,
        float *c,
        unsigned long long ldc) __arm_streaming;
#elif defined(KIRBY_ARCH_BISHENG)
__arm_new("za") void kmm_sgemm_asm_2x2_sme( int k,
        float *a,
        float *b,
        float *c,
        unsigned long long ldc) __arm_streaming;
#endif

static void (*kmm_micro_kernel) (
        int    k,
        float *a,
        float *b,
        float *c,
        unsigned long long ldc
        )__arm_streaming = {
        KMM_MICRO_KERNEL
};

// End extern "C" construct block.
#ifdef __cplusplus
}
#endif

#endif

