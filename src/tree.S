#include "abi.h"

.globl C(depth)
C(depth):
    cmp x0, xzr
    b.eq 2f
    sub sp, sp, #32
    stur x29, [sp]
    stur x30, [sp, #8]
    add x29, sp, #0
    ldur x1, [x0, #8]
    stur x1, [sp, #16]
    ldur x0, [x0]
    bl C(depth)
    stur x0, [sp, #24]
    ldur x0, [sp, #16]
    bl C(depth)
    ldur x1, [sp, #24]
    cmp x0, x1
    b.hs 1f
    add x0, x1, #0
1:
    add x0, x0, #1
    ldur x29, [sp]
    ldur x30, [sp, #8]
    add sp, sp, #32
2:
    ret
