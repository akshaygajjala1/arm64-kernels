#include "abi.h"

.globl C(ticket_diff)
C(ticket_diff):
    mov x2, x0
    mov w0, #1
    ldr x3, [x2]
    ldr x4, [x1]
    cmp x3, x4
    b.ne 1f
    mov w0, #2
    ldrh w3, [x2, #8]
    ldrh w4, [x1, #8]
    cmp w3, w4
    b.ne 1f
    ldrb w3, [x2, #10]
    ldrb w4, [x1, #10]
    cmp w3, w4
    b.ne 1f
    mov w0, #3
    ldr x3, [x2, #16]
    ldr x4, [x1, #16]
    cmp x3, x4
    b.ne 1f
    mov w0, #4
    ldrb w3, [x2, #24]
    ldrb w4, [x1, #24]
    cmp w3, w4
    b.ne 1f
    mov w0, #5
    ldr x3, [x2, #32]
    ldr x4, [x1, #32]
    cmp x3, x4
    b.ne 1f
    mov w0, #6
    ldrb w3, [x2, #40]
    ldrb w4, [x1, #40]
    cmp w3, w4
    csel w0, wzr, w0, eq
1:  ret
