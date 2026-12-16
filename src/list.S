#include "abi.h"

.globl C(push_front)
C(push_front):
    stp x29, x30, [sp, #-32]!
    mov x29, sp
    stp x0, x1, [sp, #16]
    mov x0, #16
    bl C(malloc)
    ldp x2, x1, [sp, #16]
    ldp x29, x30, [sp], #32
    cbz x0, 3f
    ldr x3, [x2]
    stp x1, x3, [x0]
    str x0, [x2]
    cbz x3, 1f
    ldr x4, [x3, #8]
    eor x4, x4, x0
    str x4, [x3, #8]
    b 2f
1:  str x0, [x2, #8]
2:  mov w0, #1
3:  ret
