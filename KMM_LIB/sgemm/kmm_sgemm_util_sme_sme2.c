#include <stdio.h>
#include <stdlib.h>
#include <kmm_sgemm.h>
#include <kmm_config.h>

#include <arm_sve.h>
#include <arm_sme.h>

__arm_new("za") void kmm_pack_N_T_sme_sme2(
        int    m,
        int    k,
        float *X,
        int    ldX,
        int    offset,
        float *pack
        ) __arm_streaming
{
    __asm__ volatile(
        "zero {za}          \n"
        "ptrue p0.s         \n"
        "ptrue pn8.b        \n"
        "madd x11, %[off], %[ldx], xzr\n"
        "add %[xptr], %[xptr], x11, lsl #2\n"

        "cmp %[cnt], #0     \n"
        "beq 2f             \n"
        "1:                 \n"
        "mov w12, #0        \n"
        "mov w13, #1        \n"
        "mov w14, #2        \n"
        "mov w15, #3        \n"

        "add x10, %[xptr], %[ldx], lsl #6\n"
        
        "ld1w { z0.s, z8.s}, pn8/z, [%[xptr]]    \n"
        "add %[xptr], %[xptr], %[ldx], lsl #2      \n"
        "ld1w { z1.s, z9.s}, pn8/z, [%[xptr]]    \n"
        "add %[xptr], %[xptr], %[ldx], lsl #2      \n"
        "ld1w { z2.s, z10.s}, pn8/z, [%[xptr]]   \n"
        "add %[xptr], %[xptr], %[ldx], lsl #2      \n"
        "ld1w { z3.s, z11.s}, pn8/z, [%[xptr]]   \n"
        "add %[xptr], %[xptr], %[ldx], lsl #2      \n"

        "ld1w { z4.s, z12.s}, pn8/z, [%[xptr]]    \n"
        "add %[xptr], %[xptr], %[ldx], lsl #2      \n"
        "ld1w { z5.s, z13.s}, pn8/z, [%[xptr]]    \n"
        "add %[xptr], %[xptr], %[ldx], lsl #2      \n"
        "ld1w { z6.s, z14.s}, pn8/z, [%[xptr]]   \n"
        "add %[xptr], %[xptr], %[ldx], lsl #2      \n"
        "ld1w { z7.s, z15.s}, pn8/z, [%[xptr]]   \n"
        "add %[xptr], %[xptr], %[ldx], lsl #2      \n"

        "ld1w { z16.s, z24.s}, pn8/z, [%[xptr]]    \n"
        "add %[xptr], %[xptr], %[ldx], lsl #2      \n"
        "ld1w { z17.s, z25.s}, pn8/z, [%[xptr]]    \n"
        "add %[xptr], %[xptr], %[ldx], lsl #2      \n"
        "ld1w { z18.s, z26.s}, pn8/z, [%[xptr]]   \n"
        "add %[xptr], %[xptr], %[ldx], lsl #2      \n"
        "ld1w { z19.s, z27.s}, pn8/z, [%[xptr]]   \n"
        "add %[xptr], %[xptr], %[ldx], lsl #2      \n"

        "ld1w { z20.s, z28.s}, pn8/z, [%[xptr]]    \n"
        "add %[xptr], %[xptr], %[ldx], lsl #2      \n"
        "ld1w { z21.s, z29.s}, pn8/z, [%[xptr]]    \n"
        "add %[xptr], %[xptr], %[ldx], lsl #2      \n"
        "ld1w { z22.s, z30.s}, pn8/z, [%[xptr]]   \n"
        "add %[xptr], %[xptr], %[ldx], lsl #2      \n"
        "ld1w { z23.s, z31.s}, pn8/z, [%[xptr]]   \n"
        "add %[xptr], %[xptr], %[ldx], lsl #2      \n"

        "mov za0h.s[w12, 0:3], {z0.s - z3.s}\n"
        "add w12, w12, #4\n"
        "prfm pldl2strm, [x10, #0]\n"
        "add x10, x10, %[ldx], lsl #2\n"
        "mov za0h.s[w12, 0:3], {z4.s - z7.s}\n"
        "prfm pldl2strm, [x10, #0]\n"
        "add x10, x10, %[ldx], lsl #2\n"
        "add w12, w12, #4\n"
        "mov za0h.s[w12, 0:3], {z16.s - z19.s}\n"
        "prfm pldl2strm, [x10, #0]\n"
        "add x10, x10, %[ldx], lsl #2\n"
        "add w12, w12, #4\n"
        "mov za0h.s[w12, 0:3], {z20.s - z23.s}\n"
        "prfm pldl2strm, [x10, #0]\n"
        "add x10, x10, %[ldx], lsl #2\n"

        "mov za1h.s[w13, 0:3], {z8.s - z11.s}\n"
        "prfm pldl2strm, [x10, #0]\n"
        "add x10, x10, %[ldx], lsl #2\n"
        "add w13, w13, #4\n"
        "mov za1h.s[w13, 0:3], {z12.s - z15.s}\n"
        "prfm pldl2strm, [x10, #0]\n"
        "add x10, x10, %[ldx], lsl #2\n"
        "add w13, w13, #4\n"
        "mov za1h.s[w13, 0:3], {z24.s - z27.s}\n"
        "prfm pldl2strm, [x10, #0]\n"
        "add x10, x10, %[ldx], lsl #2\n"
        "add w13, w13, #4\n"
        "mov za1h.s[w13, 0:3], {z28.s - z31.s}\n"
        "prfm pldl2strm, [x10, #0]\n"
        "add x10, x10, %[ldx], lsl #2\n"

    
    
        "ld1w { z0.s, z8.s}, pn8/z, [%[xptr]]    \n"
        "add %[xptr], %[xptr], %[ldx], lsl #2      \n"
        "ld1w { z1.s, z9.s}, pn8/z, [%[xptr]]    \n"
        "add %[xptr], %[xptr], %[ldx], lsl #2      \n"
        "ld1w { z2.s, z10.s}, pn8/z, [%[xptr]]   \n"
        "add %[xptr], %[xptr], %[ldx], lsl #2      \n"
        "ld1w { z3.s, z11.s}, pn8/z, [%[xptr]]   \n"
        "add %[xptr], %[xptr], %[ldx], lsl #2      \n"

        "ld1w { z4.s, z12.s}, pn8/z, [%[xptr]]    \n"
        "add %[xptr], %[xptr], %[ldx], lsl #2      \n"
        "ld1w { z5.s, z13.s}, pn8/z, [%[xptr]]    \n"
        "add %[xptr], %[xptr], %[ldx], lsl #2      \n"
        "ld1w { z6.s, z14.s}, pn8/z, [%[xptr]]   \n"
        "add %[xptr], %[xptr], %[ldx], lsl #2      \n"
        "ld1w { z7.s, z15.s}, pn8/z, [%[xptr]]   \n"
        "add %[xptr], %[xptr], %[ldx], lsl #2      \n"

        "ld1w { z16.s, z24.s}, pn8/z, [%[xptr]]    \n"
        "add %[xptr], %[xptr], %[ldx], lsl #2      \n"
        "ld1w { z17.s, z25.s}, pn8/z, [%[xptr]]    \n"
        "add %[xptr], %[xptr], %[ldx], lsl #2      \n"
        "ld1w { z18.s, z26.s}, pn8/z, [%[xptr]]   \n"
        "add %[xptr], %[xptr], %[ldx], lsl #2      \n"
        "ld1w { z19.s, z27.s}, pn8/z, [%[xptr]]   \n"
        "add %[xptr], %[xptr], %[ldx], lsl #2      \n"

        "ld1w { z20.s, z28.s}, pn8/z, [%[xptr]]    \n"
        "add %[xptr], %[xptr], %[ldx], lsl #2      \n"
        "ld1w { z21.s, z29.s}, pn8/z, [%[xptr]]    \n"
        "add %[xptr], %[xptr], %[ldx], lsl #2      \n"
        "ld1w { z22.s, z30.s}, pn8/z, [%[xptr]]   \n"
        "add %[xptr], %[xptr], %[ldx], lsl #2      \n"
        "ld1w { z23.s, z31.s}, pn8/z, [%[xptr]]   \n"
        "add %[xptr], %[xptr], %[ldx], lsl #2      \n"

        "mov za2h.s[w14, 0:3], {z0.s - z3.s}\n"
        "add w14, w14, #4\n"
        "mov za2h.s[w14, 0:3], {z4.s - z7.s}\n"
        "add w14, w14, #4\n"
        "mov za2h.s[w14, 0:3], {z16.s - z19.s}\n"
        "add w14, w14, #4\n"
        "mov za2h.s[w14, 0:3], {z20.s - z23.s}\n"

        "mov za3h.s[w15, 0:3], {z8.s - z11.s}\n"
        "add w15, w15, #4\n"
        "mov za3h.s[w15, 0:3], {z12.s - z15.s}\n"
        "add w15, w15, #4\n"
        "mov za3h.s[w15, 0:3], {z24.s - z27.s}\n"
        "add w15, w15, #4\n"
        "mov za3h.s[w15, 0:3], {z28.s - z31.s}\n"



        "mov w12, #0        \n"
        "mov w13, #1        \n"
        "mov w14, #2        \n"
        "mov w15, #3        \n"

        "mov { z0.s - z3.s }, za0v.s[w12, 0:3]\n"
        "add w12, w12, #4\n"
        "mov { z4.s - z7.s }, za0v.s[w12, 0:3]\n"
        "add w12, w12, #4\n"
        "mov { z16.s - z19.s }, za0v.s[w12, 0:3]\n"
        "add w12, w12, #4\n"
        "mov { z20.s - z23.s }, za0v.s[w12, 0:3]\n"

        "mov { z8.s - z11.s }, za2v.s[w14, 0:3]\n"
        "add w14, w14, #4\n"
        "mov { z12.s - z15.s }, za2v.s[w14, 0:3]\n"
        "add w14, w14, #4\n"
        "mov { z24.s - z27.s }, za2v.s[w14, 0:3]\n"
        "add w14, w14, #4\n"
        "mov { z28.s - z31.s }, za2v.s[w14, 0:3]\n"

        "st1w { z0.s, z8.s }, pn8, [%[_xptr]]\n"
        "add %[_xptr], %[_xptr], #128\n"
        "st1w { z1.s, z9.s }, pn8, [%[_xptr]]\n"
        "add %[_xptr], %[_xptr], #128\n"
        "st1w { z2.s, z10.s }, pn8, [%[_xptr]]\n"
        "add %[_xptr], %[_xptr], #128\n"
        "st1w { z3.s, z11.s }, pn8, [%[_xptr]]\n"
        "add %[_xptr], %[_xptr], #128\n"

        "st1w { z4.s, z12.s }, pn8, [%[_xptr]]\n"
        "add %[_xptr], %[_xptr], #128\n"
        "st1w { z5.s, z13.s }, pn8, [%[_xptr]]\n"
        "add %[_xptr], %[_xptr], #128\n"
        "st1w { z6.s, z14.s }, pn8, [%[_xptr]]\n"
        "add %[_xptr], %[_xptr], #128\n"
        "st1w { z7.s, z15.s }, pn8, [%[_xptr]]\n"
        "add %[_xptr], %[_xptr], #128\n"

        "st1w { z16.s, z24.s }, pn8, [%[_xptr]]\n"
        "add %[_xptr], %[_xptr], #128\n"
        "st1w { z17.s, z25.s }, pn8, [%[_xptr]]\n"
        "add %[_xptr], %[_xptr], #128\n"
        "st1w { z18.s, z26.s }, pn8, [%[_xptr]]\n"
        "add %[_xptr], %[_xptr], #128\n"
        "st1w { z19.s, z27.s }, pn8, [%[_xptr]]\n"
        "add %[_xptr], %[_xptr], #128\n"

        "st1w { z20.s, z28.s }, pn8, [%[_xptr]]\n"
        "add %[_xptr], %[_xptr], #128\n"
        "st1w { z21.s, z29.s }, pn8, [%[_xptr]]\n"
        "add %[_xptr], %[_xptr], #128\n"
        "st1w { z22.s, z30.s }, pn8, [%[_xptr]]\n"
        "add %[_xptr], %[_xptr], #128\n"
        "st1w { z23.s, z31.s }, pn8, [%[_xptr]]\n"
        "add %[_xptr], %[_xptr], #128\n"



        "mov { z0.s - z3.s }, za1v.s[w13, 0:3]\n"
        "add w13, w13, #4\n"
        "mov { z4.s - z7.s }, za1v.s[w13, 0:3]\n"
        "add w13, w13, #4\n"
        "mov { z16.s - z19.s }, za1v.s[w13, 0:3]\n"
        "add w13, w13, #4\n"
        "mov { z20.s - z23.s }, za1v.s[w13, 0:3]\n"

        "mov { z8.s - z11.s }, za3v.s[w15, 0:3]\n"
        "add w15, w15, #4\n"
        "mov { z12.s - z15.s }, za3v.s[w15, 0:3]\n"
        "add w15, w15, #4\n"
        "mov { z24.s - z27.s }, za3v.s[w15, 0:3]\n"
        "add w15, w15, #4\n"
        "mov { z28.s - z31.s }, za3v.s[w15, 0:3]\n"

        "st1w { z0.s, z8.s }, pn8, [%[_xptr]]\n"
        "add %[_xptr], %[_xptr], #128\n"
        "st1w { z1.s, z9.s }, pn8, [%[_xptr]]\n"
        "add %[_xptr], %[_xptr], #128\n"
        "st1w { z2.s, z10.s }, pn8, [%[_xptr]]\n"
        "add %[_xptr], %[_xptr], #128\n"
        "st1w { z3.s, z11.s }, pn8, [%[_xptr]]\n"
        "add %[_xptr], %[_xptr], #128\n"

        "st1w { z4.s, z12.s }, pn8, [%[_xptr]]\n"
        "add %[_xptr], %[_xptr], #128\n"
        "st1w { z5.s, z13.s }, pn8, [%[_xptr]]\n"
        "add %[_xptr], %[_xptr], #128\n"
        "st1w { z6.s, z14.s }, pn8, [%[_xptr]]\n"
        "add %[_xptr], %[_xptr], #128\n"
        "st1w { z7.s, z15.s }, pn8, [%[_xptr]]\n"
        "add %[_xptr], %[_xptr], #128\n"

        "st1w { z16.s, z24.s }, pn8, [%[_xptr]]\n"
        "add %[_xptr], %[_xptr], #128\n"
        "st1w { z17.s, z25.s }, pn8, [%[_xptr]]\n"
        "add %[_xptr], %[_xptr], #128\n"
        "st1w { z18.s, z26.s }, pn8, [%[_xptr]]\n"
        "add %[_xptr], %[_xptr], #128\n"
        "st1w { z19.s, z27.s }, pn8, [%[_xptr]]\n"
        "add %[_xptr], %[_xptr], #128\n"

        "st1w { z20.s, z28.s }, pn8, [%[_xptr]]\n"
        "add %[_xptr], %[_xptr], #128\n"
        "st1w { z21.s, z29.s }, pn8, [%[_xptr]]\n"
        "add %[_xptr], %[_xptr], #128\n"
        "st1w { z22.s, z30.s }, pn8, [%[_xptr]]\n"
        "add %[_xptr], %[_xptr], #128\n"
        "st1w { z23.s, z31.s }, pn8, [%[_xptr]]\n"
        "add %[_xptr], %[_xptr], #128\n"

        "subs %[xptr], %[xptr], %[ldx], lsl #7\n"
        "add %[xptr], %[xptr], #128\n"
        "subs x10, x10, %[ldx], lsl #5\n"
        "add  x10, x10, #128\n"

        "subs %[cnt], %[cnt], #32          \n"
        "b.ne 1b                            \n"
        "2:                                 \n"
        : [xptr] "+r"(X)
        , [_xptr] "+r"(pack)
        : [ldx] "r"((long)ldX)
        , [off] "r"((long)offset)
        , [cnt] "r"(k)
        : "x11", "cc", "memory"
    );
}

__arm_new("za") void kmm_pack_N_N_sme_sme2(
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
        "ld1w { z0.s, z1.s}, pn8/z, [%[xptr]]    \n"
        "add %[xptr], %[xptr], %[ldx], lsl #2           \n"
        "st1w { z0.s, z1.s }, pn8, [%[_xptr]]   \n"
        "add %[_xptr], %[_xptr], #128                   \n"
        "ld1w { z2.s, z3.s}, pn8/z, [%[xptr]]    \n"
        "add %[xptr], %[xptr], %[ldx], lsl #2           \n"
        "st1w { z2.s, z3.s }, pn8, [%[_xptr]]   \n"
        "add %[_xptr], %[_xptr], #128                   \n"
        "ld1w { z4.s, z5.s}, pn8/z, [%[xptr]]    \n"
        "add %[xptr], %[xptr], %[ldx], lsl #2           \n"
        "st1w { z4.s, z5.s }, pn8, [%[_xptr]]   \n"
        "add %[_xptr], %[_xptr], #128                   \n"
        "ld1w { z6.s, z7.s}, pn8/z, [%[xptr]]    \n"
        "add %[xptr], %[xptr], %[ldx], lsl #2           \n"
        "st1w { z6.s, z7.s }, pn8, [%[_xptr]]   \n"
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