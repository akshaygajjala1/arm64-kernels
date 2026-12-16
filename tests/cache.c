#include "cache.h"
#include <assert.h>

int main(void) {
    uint64_t matrix = 0;
    assert(touch_line(8, &matrix) == 8 && matrix == 0);
    assert(touch_line(0, &matrix) == 1);
    assert(matrix == 0x0101010101010100ULL);
    assert(touch_line(0, &matrix) == 1);
    for (unsigned i = 1; i < 8; ++i)
        assert(touch_line(i, &matrix) == (i + 1) % 8);
}
