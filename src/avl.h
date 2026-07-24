#pragma once

#include <stddef.h>
#include <stdint.h>

struct AVLNode {
    AVLNode *parent = NULL;
    AVLNode *left = NULL;
    AVLNode *right = NULL;
    uint32_t height = 0;
};

inline void avl_init(AVLNode *node) {
    node->left = node->right = node->parent = NULL;
    node->height = 1;
}

// Rebalance from `node` up to the root. Returns the new root.
AVLNode *avl_fix(AVLNode *node);

// Remove `node` from the tree. Returns the new root.
AVLNode *avl_del(AVLNode *node);
