#include "abi.h"

.globl C(touch_line)
C(touch_line):
    cmp w0, #8
    b.hs 1f
    ldr x2, [x1]
    // Row i records which lines have been used more recently than i.
    mov x3, #0x0101010101010101
    lsl x3, x3, x0
    orr x2, x2, x3
    mov x4, #255
    lsl w5, w0, #3
    lsl x4, x4, x5
    bic x2, x2, x4
    str x2, [x1]
    orr x2, x2, x2, lsr #32
    orr x2, x2, x2, lsr #16
    orr x2, x2, x2, lsr #8
    mvn w2, w2
    rbit w2, w2
    clz w0, w2
    ret
1:  mov w0, #8
    ret
