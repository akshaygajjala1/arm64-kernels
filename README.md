# AArch64 assembly exercises

Eight functions adapted from my learnings in an assembly lab. The implementations are in ARMv8-A assembly, with C tests built using GCC or Clang.

## Functions

- [`touch_line`](src/cache.S) tracks the least recently used (LRU) line in an eight-way cache using one 64-bit word.
- [`encode_utf8` and `decode_utf8`](src/utf8.S) convert between Unicode scalar values and one to four UTF-8 bytes.
- [`ticket_diff`](src/ticket.S) finds the first field that differs between two C structs, skipping padding and comparing floating-point values bit for bit.
- [`depth`](src/tree.S) recursively computes the height of a binary tree. An empty tree has depth zero.
- [`push_front`, `pop_front` and `sum_from`](src/list.S) allocate and free nodes in an XOR linked list and sum its values from either end.

## How the LRU works

Each byte holds one row of an 8 × 8 matrix. Bit `j` in row `i` means line `j` was accessed more recently than line `i`. Accessing line 3 sets column 3 and clears row 3. That makes line 3 the newest line.

OR the eight rows together and look for the first zero bit. Its position gives the eviction candidate. Starting from an empty matrix, touching lines 0 through 7 in order makes 0 the oldest. Touch 0 again and the victim becomes 1.

The cache and tree routines keep the lab’s restricted instruction set, using 64-bit registers, explicit shifts and unscaled loads and stores. The other routines use additional AArch64 instructions.

## Build and test

On a little-endian AArch64 host with Make and a UTF-8 locale, choose either compiler.

```sh
make test CC=gcc
# Or rebuild with Clang
make clean && make test CC=clang
```

[See test results](RESULTS.md)
