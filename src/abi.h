// Darwin decorates C symbols. ELF uses the spelling from the header.
#ifdef __APPLE__
#define C(name) _##name
#else
#define C(name) name
.section .note.GNU-stack,"",%progbits
#endif
.text
.p2align 2
#define ENTRY(name) .globl C(name) ; C(name):
