#include "arm_sve.h"
#include "arm_sme.h"
#include "kmm_sgemm_kernel.h"
#include "stdio.h"


__arm_new("za") void kmm_sgemm_asm_2x2_sme( int    k,
    float *a,
    float *b,
    float *c,
    dim_t ldc ) __arm_streaming
{
    __asm__ __volatile__ (
        "zero {za}\n"
        "ptrue p0.s\n"

        "mov x16, %[cp]\n"
        "add x17, x16, #64\n"
        "lsl x26, %[ldc], #2\n"
        "add x19, x16, x26, lsl #4\n"
        "add x20, x19, #64\n"
        "mov w12, #0\n"
        "10:\n"
        "ld1w {za0h.s[w12, 0]}, p0/z, [x16]\n"
        "ld1w {za1h.s[w12, 0]}, p0/z, [x17]\n"
        "ld1w {za2h.s[w12, 0]}, p0/z, [x19]\n"
        "ld1w {za3h.s[w12, 0]}, p0/z, [x20]\n"
        "add x16, x16, x26\n"
        "add x17, x17, x26\n"
        "add x19, x19, x26\n"
        "add x20, x20, x26\n"
        "add w12, w12, #1\n"
        "cmp w12, #16\n"
        "b.ne 10b\n"

        "mov x21, %[ap]\n"
        "mov x22, %[bp]\n"
        "mov x25, %[cnt]\n"
        "cmp x25, #0\n"
        "beq 2f\n"
        "1:\n"

        "ld1w { z2.s }, p0/z, [x22]\n"
        "ld1w { z0.s }, p0/z, [x21]\n"
        "fmopa za0.s, p0/m, z0.s, z2.s\n"
        "ld1w { z3.s }, p0/z, [x22, %[off], lsl #2]\n"
        "fmopa za1.s, p0/m, z0.s, z3.s\n"
        "ld1w { z1.s }, p0/z, [x21, %[off], lsl #2]\n"
        "fmopa za2.s, p0/m, z1.s, z2.s\n"
        "add x22, x22, #128\n"
        "fmopa za3.s, p0/m, z1.s, z3.s\n"
        "add x21, x21, #128\n"

        "subs x25, x25, #1\n"
        "b.ne 1b\n"
        "2:\n"

        "mov x16, %[cp]\n"
        "add x17, x16, #64\n"
        "add x19, x16, x26, lsl #4\n"
        "add x20, x19, #64\n"
        "mov w12, #0\n"
        "20:\n"
        "st1w {za0h.s[w12, 0]}, p0, [x16]\n"
        "st1w {za1h.s[w12, 0]}, p0, [x17]\n"
        "st1w {za2h.s[w12, 0]}, p0, [x19]\n"
        "st1w {za3h.s[w12, 0]}, p0, [x20]\n"
        "add x16, x16, x26\n"
        "add x17, x17, x26\n"
        "add x19, x19, x26\n"
        "add x20, x20, x26\n"
        "add w12, w12, #1\n"
        "cmp w12, #16\n"
        "b.ne 20b\n"
        :
        : [ap] "r"(a)
        , [bp] "r"(b)
        , [cp] "r"(c)
        , [cnt] "r"((long)k)
        , [ldc] "r"((long)ldc)
        , [off] "r"((long)16)
        : "memory"
        , "p0"
        , "x12", "x16", "x17", "x19", "x20", "x21", "x22", "x25", "x26"
        , "z0", "z1", "z2", "z3"
    );
}