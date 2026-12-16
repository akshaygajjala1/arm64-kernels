#include "abi.h"

.globl C(decode_utf8)
C(decode_utf8):
    mov x1, x0
    ldrb w0, [x1], #1
    cmp w0, #128
    b.lo 3f
    mov w2, #1
    cmp w0, #224
    b.lo 1f
    add w2, w2, #1
    cmp w0, #240
    b.lo 1f
    add w2, w2, #1
1:  // A lead byte has (6 - continuation count) payload bits.
    mov w3, #63
    lsr w3, w3, w2
    and w0, w0, w3
2:  ldrb w3, [x1], #1
    and w3, w3, #63
    orr w0, w3, w0, lsl #6
    subs w2, w2, #1
    b.ne 2b
3:  ret
