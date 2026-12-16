#include "ticket.h"
#include <assert.h>
#include <stddef.h>

int main(void) {
    Ticket a = {0}, b = {0};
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
