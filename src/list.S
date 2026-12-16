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

.globl C(pop_front)
C(pop_front):
    ldr x1, [x0]
    cbz x1, 3f
    ldr x2, [x1, #8]
    str x2, [x0]
    cbz x2, 1f
    ldr x3, [x2, #8]
    eor x3, x3, x1
    str x3, [x2, #8]
    b 2f
1:  str xzr, [x0, #8]
2:  mov x0, x1
    b C(free)
3:  ret

.globl C(sum_from)
C(sum_from):
    mov x1, xzr
    mov x2, xzr
1:  cbz x0, 2f
    ldp x3, x4, [x0]
    add x2, x2, x3
    eor x4, x4, x1          // next = neighbors XOR previous
    mov x1, x0
    mov x0, x4
    b 1b
2:  mov x0, x2
    ret
