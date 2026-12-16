#include "ticket.h"
#include <assert.h>
#include <stddef.h>

_Static_assert(offsetof(Ticket, seat) == 8, "seat");
_Static_assert(offsetof(Ticket, amount) == 16, "amount");
_Static_assert(offsetof(Ticket, vip) == 24, "vip");
_Static_assert(offsetof(Ticket, related) == 32, "related");
_Static_assert(offsetof(Ticket, refundable) == 40, "refundable");

int main(void) {
    Ticket a = {0}, b = {0};
    ((unsigned char *)&b)[11] = 0xff; // padding after the seat
    assert(ticket_diff(&a, &b) == 0);
    b.refundable = true;
    assert(ticket_diff(&a, &b) == 6);
    b.related = &a;
    assert(ticket_diff(&a, &b) == 5);
    b.vip = true;
    assert(ticket_diff(&a, &b) == 4);
    b.amount = -0.0;
    assert(ticket_diff(&a, &b) == 3);
    b.seat[2] = 'B';
    assert(ticket_diff(&a, &b) == 2);
    b.number = 1;
    assert(ticket_diff(&a, &b) == 1);
}
