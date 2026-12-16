#include "utf8.h"
#include <assert.h>

int main(void) {
    assert(decode_utf8((uint8_t[]){0x41}) == 65);
    assert(decode_utf8((uint8_t[]){0xc2, 0xa2}) == 0xa2);
    assert(decode_utf8((uint8_t[]){0xe2, 0x82, 0xac}) == 0x20ac);
    assert(decode_utf8((uint8_t[]){0xf0, 0x9f, 0x98, 0x80}) == 0x1f600);
}
