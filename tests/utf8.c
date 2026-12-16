#include "utf8.h"
#include <assert.h>

int main(void) {
    assert(decode_utf8((uint8_t[]){0x41}) == 65);
    assert(decode_utf8((uint8_t[]){0xc2, 0xa2}) == 0xa2);
    assert(decode_utf8((uint8_t[]){0xe2, 0x82, 0xac}) == 0x20ac);
    assert(decode_utf8((uint8_t[]){0xf0, 0x9f, 0x98, 0x80}) == 0x1f600);

    uint8_t buf[6] = {42, 0, 0, 0, 0, 43};
    for (uint32_t cp = 0; cp <= 0x110000; ++cp) {
        unsigned n = encode_utf8(cp, buf + 1);
        assert(buf[0] == 42 && buf[5] == 43);
        if ((cp >= 0xd800 && cp <= 0xdfff) || cp == 0x110000) {
            assert(n == 0);
            for (int j = 1; j <= 4; ++j) assert(buf[j] == 255);
            continue;
        }
        assert(n == 1u + (cp >= 128) + (cp >= 2048) + (cp >= 65536));
        assert(decode_utf8(buf + 1) == cp);
    }
}
