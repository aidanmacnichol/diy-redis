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

static uint32_t avl_height(AVLNode *node);
static void avl_update(AVLNode *node); 