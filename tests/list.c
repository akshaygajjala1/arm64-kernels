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

    for (unsigned i = 1; i <= 1024; ++i) assert(push_front(&list, i));
    for (unsigned i = 1024; i; --i) {
        assert(list.first->value == i && list.last->value == 1);
        assert(sum_from(list.first) == i * (i + 1) / 2);
        assert(sum_from(list.last) == sum_from(list.first));
        pop_front(&list);
    }
    assert(!list.first && !list.last);
}
