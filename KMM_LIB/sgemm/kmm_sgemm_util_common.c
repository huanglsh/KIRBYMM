#include <stdio.h>
#include <stdlib.h>
#include <kmm_sgemm.h>
#include <kmm_config.h>

#include <arm_sve.h>
#include <arm_sme.h>

/*
 *
 *
 */ 
float *kmm_malloc_aligned(
        int    m,
        int    n,
        int    size
        )
{
    float *ptr;
    int    err;

    err = posix_memalign( (void**)&ptr, (size_t)GEMM_SIMD_ALIGN_SIZE, size * m * n );

    if ( err ) {
        printf( "kmm_malloc_aligned(): posix_memalign() failures" );
        exit( 1 );    
    }

    return ptr;
}

void kmm_pack_N_T(
        int    m,
        int    k,
        float *X,
        int    ldX,
        int    offset,
        float *pack
        )
{

#ifdef KIRBY_ARCH_APPLE
    kmm_pack_N_T_sme_sme2( m, k, X, ldX, offset, pack );
#elif defined(KIRBY_ARCH_BISHENG)
    kmm_pack_N_T_sve_sve2_sme( m, k, X, ldX, offset, pack );
#endif
}

void kmm_pack_N_N(
        int    n,
        int    k,
        float *X,
        int    ldX,
        int    offset,
        float *pack
        )
{
#ifdef KIRBY_ARCH_APPLE
    kmm_pack_N_N_sme_sme2( n, k, X, ldX, offset, pack );
#elif defined(KIRBY_ARCH_BISHENG)
    kmm_pack_N_N_sve_sve2_sme( n, k, X, ldX, offset, pack );
#endif
}
