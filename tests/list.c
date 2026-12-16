#include "list.h"
#include <assert.h>

int main(void) {
    List list = {0};
    pop_front(&list);
    assert(sum_from(list.first) == 0);
    assert(push_front(&list, UINT64_MAX));
    assert(list.first == list.last);
    assert(push_front(&list, 2));
    assert(sum_from(list.last) == 1);
    pop_front(&list);
    pop_front(&list);
    assert(!list.first && !list.last);
}
