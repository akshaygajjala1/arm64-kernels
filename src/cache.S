#include "abi.h"

.globl C(touch_line)
C(touch_line):
    ubfm x0, x0, #0, #31
    movz x6, #8
    cmp x0, x6
    b.hs 3f

    // Set column i in all eight rows, then clear row i.
    ldur x2, [x1]
    movz x3, #1
    lsl x3, x3, x0
    lsl x4, x3, #8
    orr x3, x3, x4
    lsl x4, x3, #16
    orr x3, x3, x4
    lsl x4, x3, #32
    orr x3, x3, x4
    orr x2, x2, x3
    movz x4, #255
    lsl x5, x0, #3
    lsl x4, x4, x5
    mvn x4, x4
    ands x2, x2, x4
    stur x2, [x1]

    // OR the rows into the low byte and find the first zero bit.
    lsr x3, x2, #32
    orr x2, x2, x3
    lsr x3, x2, #16
    orr x2, x2, x3
    lsr x3, x2, #8
    orr x2, x2, x3
    movz x0, #0
    movz x3, #1
1:
    ands xzr, x2, x3
    b.eq 2f
    add x0, x0, #1
    lsr x2, x2, #1
    cmp x0, x6
    b.lo 1b
2:
    ret
3:
    movz x0, #8
    ret
