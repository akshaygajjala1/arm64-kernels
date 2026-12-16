# ARM64 kernels

Eight small AArch64 routines with C callers. The quickest example is an eight-way cache. Touch a line and the function updates a single 64-bit matrix, then tells you which line to evict.

```c
#include "cache.h"
uint64_t state = 0;
unsigned victim = touch_line(0, &state); // 1, the first untouched line
```

Run `make test` on Apple Silicon or little-endian Linux ARM64 with a C11 compiler, Make and a UTF-8 locale. Run `make elf` with Clang to inspect Linux objects from another host. Cross-assembly only checks the build.

| Source | Contract | What to look for |
| --- | --- | --- |
| [Cache](src/cache.S) | Line 0–7, zero-initialized matrix | OR-fold rows and count trailing zeros. Invalid lines return 8 without updating state. |
| [UTF-8](src/utf8.S) | Decode one valid sequence, encode into four bytes | Invalid scalars encode as four FF bytes with length zero. The decoder assumes well-formed input. |
| [Tickets](src/ticket.S) | Return 0 or the first unequal field number | Ignore padding and compare the raw bits of a double. |
| [Trees](src/tree.S) | Empty depth 0, leaf depth 1 | Each live nonempty call takes 32 stack bytes. Use bounded acyclic input. |
| [XOR list](src/list.S) | Push, pop and sum from either end | Initialize both endpoints to zero. Pop until empty to release nodes. Use ordinary untagged 64-bit pointers. |

## Origin

Reworked from Akshay Gajjala’s CS 429 assembly exercises at revision `81a8799`. This standalone version changes the interfaces and instruction choices and uses independent tests. The course template, grading binaries and verifier stay in the original repository. This is separate from the class submission.

See the [isolated host procedure](SANDBOX.md) for an optional Graviton run.
