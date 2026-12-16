#include "abi.h"

.globl C(depth)
C(depth):
    cbz x0, 1f
    stp x29, x30, [sp, #-32]!
    mov x29, sp
    ldp x0, x1, [x0]
    str x1, [sp, #16]
    bl C(depth)
    str x0, [sp, #24]
    ldr x0, [sp, #16]
    bl C(depth)
    ldr x1, [sp, #24]
    cmp x0, x1
    csel x0, x0, x1, hi
    add x0, x0, #1
    ldp x29, x30, [sp], #32
1:  ret
