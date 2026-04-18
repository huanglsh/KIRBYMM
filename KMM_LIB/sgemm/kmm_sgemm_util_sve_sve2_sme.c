#include <stdio.h>
#include <stdlib.h>
#include <kmm_sgemm.h>
#include <kmm_config.h>

#include <arm_sve.h>
#include <arm_sme.h>


__arm_new("za") void kmm_pack_N_T_sve_sve2_sme(
        int    m,
        int    k,
        float *X,
        int    ldX,
        int    offset,
        float *pack
        ) __arm_streaming
{
    __asm__ __volatile__(
        "ptrue p0.s                                 \n"
        "mov x20, %[xptr]                           \n"
        "mov x21, %[packptr]                        \n"
        "mov x22, %[ldx]                            \n"
        "mov x23, %[off]                            \n"
        "mov x24, %[kcnt]                           \n"
        "mov x25, #0                                \n"
        "cmp x25, x24                               \n"
        "b.ge 99f                                   \n"
        "1:                                         \n"

        "mov w12, #0                                \n"
        "10:                                        \n"
        "add x13, x23, x12                          \n"
        "madd x14, x13, x22, x25                    \n"
        "lsl x14, x14, #2                           \n"
        "add x14, x20, x14                          \n"
        "ld1w {za0h.s[w12, 0]}, p0/z, [x14]         \n"

        "add x13, x13, #16                          \n"
        "madd x15, x13, x22, x25                    \n"
        "lsl x15, x15, #2                           \n"
        "add x15, x20, x15                          \n"
        "ld1w {za1h.s[w12, 0]}, p0/z, [x15]         \n"

        "add w12, w12, #1                           \n"
        "cmp w12, #16                               \n"
        "b.ne 10b                                   \n"

        "sub x26, x24, x25                          \n"
        "mov x27, #16                               \n"
        "cmp x26, #16                               \n"
        "csel x27, x26, x27, lt                     \n"
        "mov w13, #1                                \n"
        "mov w14, #0                                \n"
        "cbz x27, 20f                               \n"
        "11:                                        \n"
        "mova z0.s, p0/m, za0v.s[w13, 0]            \n"
        "mova z1.s, p0/m, za0v.s[w14, 1]            \n"
        "st1w {z0.s}, p0, [x21]                     \n"
        "st1w {z1.s}, p0, [x21, #1, mul vl]         \n"
        "add x21, x21, #128                         \n"
        "add w14, w14, #1                           \n"
        "subs x27, x27, #1                          \n"
        "b.ne 11b                                   \n"

        "20:                                        \n"
        "add x25, x25, #16                          \n"
        "cmp x25, x24                               \n"
        "b.lt 1b                                    \n"
        "99:                                        \n"
        :
        : [kcnt] "r"((long)k)
        , [xptr] "r"(X)
        , [ldx] "r"((long)ldX)
        , [off] "r"((long)offset)
        , [packptr] "r"(pack)
        : "memory", "cc"
        , "p0"
        , "x12", "x13", "x14", "x15", "x20", "x21", "x22", "x23", "x24", "x25", "x26", "x27"
        , "z0", "z1"
    );
}

/*
 * --------------------------------------------------------------------------
 */

__arm_new("za") void kmm_pack_N_N_sve_sve2_sme(
        int    n,
        int    k,
        float *X,
        int    ldX,
        int    offset,
        float *pack
        ) __arm_streaming
{
    __asm__ volatile(
        "ptrue p0.s                                 \n"
        "ptrue pn8.b        \n"
        "add %[xptr], %[xptr], %[off], lsl #2          \n"
        "cmp %[cnt], #0                             \n"
        "beq 2f                                     \n"
        "1:                                         \n"
        "add x12, %[_xptr], #512                      \n"
        "prfm PSTL1STRM, [x12, #0]                 \n"
        "add x12, %[_xptr], #640                      \n"
        "prfm PSTL1STRM, [x12, #0]                 \n"
        "add x12, %[_xptr], #768                      \n"
        "prfm PSTL1STRM, [x12, #0]                 \n"
        "add x12, %[_xptr], #896                      \n"
        "prfm PSTL1STRM, [x12, #0]                 \n"
        "ld1w { z0.s }, p0/z, [%[xptr]]               \n"
        "ld1w { z1.s }, p0/z, [%[xptr], #1, mul vl]  \n"
        "add %[xptr], %[xptr], %[ldx], lsl #2           \n"
        "st1w { z0.s }, p0, [%[_xptr]]                \n"
        "st1w { z1.s }, p0, [%[_xptr], #1, mul vl]   \n"
        "add %[_xptr], %[_xptr], #128                   \n"
        "ld1w { z2.s }, p0/z, [%[xptr]]               \n"
        "ld1w { z3.s }, p0/z, [%[xptr], #1, mul vl]  \n"
        "add %[xptr], %[xptr], %[ldx], lsl #2           \n"
        "st1w { z2.s }, p0, [%[_xptr]]                \n"
        "st1w { z3.s }, p0, [%[_xptr], #1, mul vl]   \n"
        "add %[_xptr], %[_xptr], #128                   \n"
        "ld1w { z4.s }, p0/z, [%[xptr]]               \n"
        "ld1w { z5.s }, p0/z, [%[xptr], #1, mul vl]  \n"
        "add %[xptr], %[xptr], %[ldx], lsl #2           \n"
        "st1w { z4.s }, p0, [%[_xptr]]                \n"
        "st1w { z5.s }, p0, [%[_xptr], #1, mul vl]   \n"
        "add %[_xptr], %[_xptr], #128                   \n"
        "ld1w { z6.s }, p0/z, [%[xptr]]               \n"
        "ld1w { z7.s }, p0/z, [%[xptr], #1, mul vl]  \n"
        "add %[xptr], %[xptr], %[ldx], lsl #2           \n"
        "st1w { z6.s }, p0, [%[_xptr]]                \n"
        "st1w { z7.s }, p0, [%[_xptr], #1, mul vl]   \n"
        "add %[_xptr], %[_xptr], #128                   \n"
        "subs %[cnt], %[cnt], #4                    \n"
        "b.ne 1b                                    \n"
        "2:                                         \n"
        : [xptr] "+r"(X)
        , [_xptr] "+r"(pack)
        : [ldx] "r"((long)ldX)
        , [off] "r"((long)offset)
        , [cnt] "r"(k)
        : "x12", "cc", "memory"
    );
}