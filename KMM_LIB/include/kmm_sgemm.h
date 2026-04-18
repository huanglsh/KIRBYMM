#ifndef KIRBY_SGEMM_H
#define KIRBY_SGEMM_H

// Allow C++ users to include this header file in their source code. However,
// we make the extern "C" conditional on whether we're using a C++ compiler,
// since regular C compilers don't understand the extern "C" construct.
#ifdef __cplusplus
extern "C" {
#endif

#include <math.h>

#define A( i, j ) A[ (i)*lda + (j) ]
#define B( i, j ) B[ (i)*ldb + (j) ]
#define C( i, j ) C[ (i)*ldc + (j) ]
#define C_ref( i, j ) C_ref[ (i)*ldc_ref + (j) ]

void kmm_sgemm(
        int    m,
        int    n,
        int    k,
        float *A,
        int    lda,
        float *B,
        int    ldb,
        float *C,
        int    ldc
        );

float *kmm_malloc_aligned(
        int    m,
        int    n,
        int    size
        );

void kmm_pack_N_T(
        int    m,
        int    k,
        float *XA,
        int    ldXA,
        int    offseta,
        float *packA
        ) ;

void kmm_pack_N_N(
        int    n,
        int    k,
        float *XB,
        int    ldXB, 
        int    offsetb,
        float *packB
        ) ;

#ifdef KIRBY_ARCH_APPLE
__arm_new("za") void kmm_pack_N_T_sme_sme2(
        int    m,
        int    k,
        float *X,
        int    ldX,
        int    offset,
        float *pack
        ) __arm_streaming;

__arm_new("za") void kmm_pack_N_N_sme_sme2(
        int    n,
        int    k,
        float *X,
        int    ldX,
        int    offset,
        float *pack
        ) __arm_streaming;
#elif defined(KIRBY_ARCH_BISHENG)
void kmm_pack_N_T_sve_sve2_sme(
        int    m,
        int    k,
        float *X,
        int    ldX,
        int    offset,
        float *pack
        );

void kmm_pack_N_N_sve_sve2_sme(
        int    n,
        int    k,
        float *X,
        int    ldX,
        int    offset,
        float *pack
        );
#endif

// End extern "C" construct block.
#ifdef __cplusplus
}
#endif

#endif

