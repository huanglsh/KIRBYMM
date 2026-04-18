#include <sys/time.h>
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <time.h> 
#include <string.h>

#include <kmm_sgemm.h>
#include <kmm_config.h>

#include <Accelerate/Accelerate.h>

static void print_usage(const char *prog)
{
    printf("Usage: %s <M> <N> <K>\n", prog);
    printf("       %s --help|-h\n\n", prog);
    printf("Arguments:\n");
    printf("  M    Rows of matrix A and C\n");
    printf("  N    Columns of matrix B and C\n");
    printf("  K    Reduction dimension (A: MxK, B: KxN)\n\n");
    printf("Example:\n");
    printf("  %s 2048 2048 2048\n", prog);
}

double get_current_time()
{
    struct timeval tv;
    gettimeofday(&tv, NULL);
    return tv.tv_sec + tv.tv_usec * 1e-6;
}
void test_kmm_sgemm(
        int m,
        int n,
        int k
        ) 
{
    int    i, j, p, nx;
    float *A, *B, *C;
    float tmp, error, flops;
    double kmm_sgemm_beg, kmm_sgemm_time;
    int    nrepeats;
    int    lda, ldb, ldc;
    double kmm_sgemm_rectime;

    A    = kmm_malloc_aligned( m + 1 , k + 1, sizeof(float) );
    B    = kmm_malloc_aligned( k , n, sizeof(float) );

    lda = k;
    ldb = n;
    ldc = ( ( n - 1 ) / SGEMM_NR + 1 ) * SGEMM_NR;
    C     = kmm_malloc_aligned( m + 10, n + 10, sizeof(float) );

    nrepeats = 3;

    srand (time(NULL));

    // Randonly generate points in [ 0, 1 ].
    for ( i = 0; i < m; i ++ ) {
        for ( p = 0; p < k; p ++ ) {
            A( i, p ) = (float)( drand48() );	
        }
    }
    for ( p = 0; p < k; p ++ ) {
        for ( j = 0; j < n; j ++ ) {
            B( p, j ) = (float)( drand48() );
        }
    }

    for ( i = 0; i < m; i ++ ) {
        for ( j = 0; j < n; j ++ ) {
            C( i, j ) = (float)( 0.0 );
        }
    }

    for ( i = 0; i < nrepeats; i ++ ) {
        kmm_sgemm_beg = get_current_time();
        {
            kmm_sgemm(
                    m,
                    n,
                    k,
                    A,
                    lda,
                    B,
                    ldb,
                    C,
                    ldc
                    );
        }
        kmm_sgemm_time = get_current_time() - kmm_sgemm_beg;

        if ( i == 0 ) {
            kmm_sgemm_rectime = kmm_sgemm_time;
        } else {
            kmm_sgemm_rectime = kmm_sgemm_time < kmm_sgemm_rectime ? kmm_sgemm_time : kmm_sgemm_rectime;
        }
    }

    // Compute overall floating point operations.
    flops = ( m * n / ( 1000.0 * 1000.0 * 1000.0 ) ) * ( 2 * k );

        printf( "%5d\t %5d\t %5d\t %5.2lf\n", 
            m, n, k, flops / kmm_sgemm_rectime );

    free( A     );
    free( B     );
    free( C     );
}

int main( int argc, char *argv[] )
{
    int    m, n, k; 

    if ( argc == 2 &&
            ( strcmp( argv[ 1 ], "--help" ) == 0 || strcmp( argv[ 1 ], "-h" ) == 0 ) ) {
        print_usage( argv[ 0 ] );
        return 0;
    }

    if ( argc != 4 ) {
        printf( "Error: require 3 arguments, but only %d provided.\n", argc - 1 );
        print_usage( argv[ 0 ] );
        return 1;
    }

    sscanf( argv[ 1 ], "%d", &m );
    sscanf( argv[ 2 ], "%d", &n );
    sscanf( argv[ 3 ], "%d", &k );

    test_kmm_sgemm( m, n, k );

    return 0;
}

