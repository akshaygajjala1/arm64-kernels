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

.globl C(encode_utf8)
C(encode_utf8):
    cmp w0, #128
    b.lo 5f
    mov w2, #2
    mov w3, #0xc0
    cmp w0, #2048
    b.lo 2f
    lsr w4, w0, #11
    cmp w4, #27               // UTF-16 surrogates
    b.eq 6f
    mov w2, #3
    mov w3, #0xe0
    cmp w0, #16, lsl #12
    b.lo 2f
    cmp w0, #272, lsl #12
    b.hs 6f
    mov w2, #4
    mov w3, #0xf0
2:  // Pack continuation bytes from right to left.
    sub w4, w2, #1
    mov w5, #0
3:  and w6, w0, #63
    orr w6, w6, #128
    orr w5, w6, w5, lsl #8
    lsr w0, w0, #6
    subs w4, w4, #1
    b.ne 3b
    orr w0, w0, w3
    orr w0, w0, w5, lsl #8
    str w0, [x1]
    mov w0, w2
    ret
5:  str w0, [x1]
    mov w0, #1
    ret
6:  mov w2, #-1
    str w2, [x1]
    mov w0, #0
    ret
