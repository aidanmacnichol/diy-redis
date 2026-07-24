#include <assert.h>
#include "avl.h"

static uint32_t max(uint32_t lhs, uint32_t rhs) {
    return lhs < rhs ? rhs : lhs; 
}


static uint32_t avl_height(AVLNode *node) {
    return node ? node->height : 0; 
}

static void avl_update(AVLNode *node) {
    node->height = 1 + max(avl_height(node->left), avl_height(node->right)); 
}

static AVLNode *rot_left(AVLNode *node) {
    AVLNode *parent = node->parent;
    AVLNode *new_node = node->right; 
    AVLNode *inner = new_node->left; 

    node->right = inner; 
    if (inner) {
        inner->parent = node;
    }
    // parent <- new_node
    new_node->parent = parent; // CAN BE NULL!!
    // new_node <-> node;
    new_node->left = node;
    node->parent = new_node;
    
    avl_update(node);
    avl_update(new_node);
    return new_node; 
}