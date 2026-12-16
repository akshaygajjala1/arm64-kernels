#pragma once
#include <stdint.h>

// Start with a zero matrix. Ties go to the lowest numbered line.
unsigned touch_line(unsigned line, uint64_t *matrix);
