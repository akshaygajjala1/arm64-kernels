#pragma once
#include <stdint.h>

// Input must contain one valid scalar. Only its encoded bytes are read.
uint32_t decode_utf8(const uint8_t *in);

// Returns byte count, or zero for invalid input. Always writes four bytes.
unsigned encode_utf8(uint32_t scalar, uint8_t out[4]);
