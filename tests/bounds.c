#define _DEFAULT_SOURCE
#define _DARWIN_C_SOURCE
#include "utf8.h"
#include <assert.h>
#include <sys/mman.h>
#include <unistd.h>

int main(void) {
    long page = sysconf(_SC_PAGESIZE);
    assert(page > 0);
    uint8_t *p = mmap(NULL, page * 2, PROT_READ | PROT_WRITE,
                      MAP_PRIVATE | MAP_ANON, -1, 0);
    assert(p != MAP_FAILED);
    assert(!mprotect(p + page, page, PROT_NONE));
    assert(encode_utf8(0x10000, p + page - 4) == 4);
    assert(decode_utf8(p + page - 4) == 0x10000);
    p[page - 1] = 'x';
    assert(decode_utf8(p + page - 1) == 'x');
    munmap(p, page * 2);
}
