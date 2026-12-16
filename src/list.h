#pragma once
#include <stdint.h>

typedef struct Link {
    uint64_t value;
    uintptr_t neighbors;
} Link;

typedef struct {
    Link *first, *last;
} List;

// Returns zero on allocation failure, leaving the original list intact.
int push_front(List *list, uint64_t value);
void pop_front(List *list);
uint64_t sum_from(const Link *endpoint);
