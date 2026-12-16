#include "utf8.h"
#include <assert.h>
#include <locale.h>
#include <string.h>
#include <wchar.h>

int main(void) {
    assert(setlocale(LC_CTYPE, "en_US.UTF-8") || setlocale(LC_CTYPE, "C.UTF-8"));
    mbstate_t state = {0};
    for (uint32_t cp = 0; cp <= 0x10ffff; ++cp) {
        if (cp >= 0xd800 && cp <= 0xdfff) continue;
        uint8_t actual[4];
        char expected[16];
        size_t n = wcrtomb(expected, (wchar_t)cp, &state);
        assert(n <= 4 && n == encode_utf8(cp, actual));
        assert(memcmp(expected, actual, n) == 0);
    }
}
