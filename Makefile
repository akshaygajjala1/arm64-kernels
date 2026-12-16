CFLAGS ?= -O2 -Wall -Wextra -Werror -std=c11
ASM := $(wildcard src/*.S)
TESTS := $(patsubst tests/%.c,build/%,$(wildcard tests/*.c))

.PHONY: test clean
test: $(TESTS)
	@set -e; for t in $(TESTS); do echo "$$t"; ./$$t; done

build/%: tests/%.c $(ASM) $(wildcard src/*.h)
	@mkdir -p build
	$(CC) $(CFLAGS) -Isrc $< $(ASM) -o $@

clean:
	rm -rf build
