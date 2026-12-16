#pragma once
#include <stdint.h>

// Input must contain one valid scalar. Only its encoded bytes are read.
uint32_t decode_utf8(const uint8_t *in);
