#include <stdio.h>
#include <stdlib.h>
#include <kmm_config.h>
#include <kmm_sgemm_kernel.h>
#include <kmm_sgemm.h>
#define min( i, j ) ( (i)<(j) ? (i): (j) )

inline void kmm_macro_kernel(
        int    m,
        int    n,
        int    k,
        float *packA,
        float *packB,
        float *C,
        int    ldc
        )
{
    int    i, ii, j;

    for ( j = 0; j < n; j += SGEMM_NR ) {                        // Loop 4
        for ( i = 0; i < m; i += SGEMM_MR ) {                    // Loop 5
            ( *kmm_micro_kernel ) (
                    k,
                    &packA[ i * k ],
                    &packB[ j * k ],
                    &C[ i * ldc + j ],
                    (unsigned long long) ldc
                    );
        }                                                        // Loop 5
    }                                                            // Loop 4
}

void kmm_sgemm(
        int    m,
        int    n,
        int    k,
        float *XA,
        int    lda,
        float *XB,
        int    ldb,
        float *C,        
        int    ldc        
        )
{
    int    i, j, p;
    int    ic, ib, jc, jb, pc, pb;
    int    ir, jr;
    float *packA, *packB;
    char   *str;

    // Early return if possible
    if ( m == 0 || n == 0 || k == 0 ) {
        printf( "kmm_sgemm(): early return\n" );
        return;
    }

    // Allocate packing buffers
    packA  = kmm_malloc_aligned( SGEMM_KC, ( SGEMM_MC + 1 ) , sizeof(float) );
    packB  = kmm_malloc_aligned( SGEMM_KC, ( SGEMM_NC + 1 ) , sizeof(float) );
    for ( jc = 0; jc < n; jc += SGEMM_NC ) {                       // Loop 1
        jb = min( n - jc, SGEMM_NC );
        for ( pc = 0; pc < k; pc += SGEMM_KC ) {                   // Loop 2
            pb = min( k - pc, SGEMM_KC );


            for ( j = 0; j < jb; j += SGEMM_NR ) {
                kmm_pack_N_N(
                        min( jb - j, SGEMM_NR ),
                        pb,
                        &XB[ pc * ldb ],
                        n,
                        jc + j,
                        &packB[ j * pb ]
                        );
            }

            for ( ic = 0; ic < m; ic += SGEMM_MC ) {              // Loop 3
                ib = min( m - ic, SGEMM_MC );

                for ( i = 0; i < ib; i += SGEMM_MR ) {
                    kmm_pack_N_T(
                            min( ib - i, SGEMM_MR ),
                            pb,
                            &XA[ pc ],
                            k,
                            ic + i,
                            &packA[ 0 * SGEMM_MC * pb + i * pb ]
                            );
                }


                kmm_macro_kernel(
                        ib,
                        jb,
                        pb,
                        packA  + 0 * SGEMM_MC * pb,
                        packB,
                        &C[ ic * ldc + jc ], 
                        ldc
                        );

            }                                                  // Loop 3
        }                                                      // Loop 2
    }                                                          // Loop 1    


    free( packA );
    free( packB );
}