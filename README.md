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

## Local check

On macOS 26.6 arm64 with Apple Clang 21.0.0 at `-O2`, `make clean && make test && make elf` passed seven native executables and produced five AArch64 ELF objects.

- All 1,112,064 Unicode scalar values matched libc byte for byte and round-tripped. Separate checks covered surrogates, output canaries and a guard page.
- The cache agreed with a timestamp model for 100,000 seeded accesses after warm-up.
- List sums matched from both ends through 1,024 removals. The tree reached depth 1,025 with the longest branch on either side.
- Ticket comparisons distinguished positive and negative zero and skipped a modified padding byte.

Linux execution and hosted CI remain unverified.
