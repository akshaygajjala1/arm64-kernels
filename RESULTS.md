# Local checks

On macOS 26.6 arm64 with Apple Clang 21.0.0 at `-O2`, `make clean && make test && make elf` passed seven native executables and produced five AArch64 ELF objects.

- All 1,112,064 Unicode scalar values matched libc byte for byte and round-tripped. Separate checks covered surrogates, output canaries and a guard page.
- The cache agreed with a timestamp model for 100,000 seeded accesses after warm-up.
- List sums matched from both ends through 1,024 removals. The tree reached depth 1,025 with the longest branch on either side.
- Ticket comparisons distinguished positive and negative zero and skipped a modified padding byte.

Linux execution and hosted CI remain unverified.

The cache and tree routines also passed the original lab's per-instruction checks. The other routines use the wider AArch64 instruction set. See [SANDBOX.md](SANDBOX.md) for an optional isolated Linux run.
