#pragma once
#include <stdint.h>
#include <stdbool.h>

typedef struct Ticket {
    uint64_t number;
    char seat[3];
    double amount;
    bool vip;
    struct Ticket *related;
    bool refundable;
} Ticket;

// First different field, counting from one. Prices compare by bit pattern.
unsigned ticket_diff(const Ticket *a, const Ticket *b);
