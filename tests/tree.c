#include "tree.h"
#include <assert.h>

int main(void) {
    Tree path[1024] = {0};
    assert(depth(0) == 0);
    assert(depth(path) == 1);
    for (unsigned i = 1; i < 1024; ++i) {
        if (i % 2) path[i].left = &path[i-1];
        else path[i].right = &path[i-1];
    }
    Tree leaf = {0}, root = {path + 1023, &leaf, 0};
    assert(depth(&root) == 1025);
    root.left = &leaf;
    root.right = path + 1023;
    assert(depth(&root) == 1025);
}
