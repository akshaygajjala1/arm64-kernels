#pragma once
typedef struct Tree {
    struct Tree *left, *right;
    unsigned long value;
} Tree;

unsigned long depth(const Tree *root);
