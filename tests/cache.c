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

    unsigned age[8] = {0,1,2,3,4,5,6,7};
    uint32_t seed = 17;
    for (unsigned t = 8; t < 100008; ++t) {
        seed = seed * 1664525u + 1013904223u;
        unsigned hit = seed >> 29;
        age[hit] = t;
        unsigned oldest = 0;
        for (unsigned i = 1; i < 8; ++i)
            if (age[i] < age[oldest]) oldest = i;
        assert(touch_line(hit, &matrix) == oldest);
    }
}
