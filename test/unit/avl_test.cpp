#include <algorithm>
#include <cstddef>
#include <vector>

#include <gtest/gtest.h>

#include "avl.h"

namespace {

// -----------------------------------------------------------------------------
// SETUP + HELPERS
// -----------------------------------------------------------------------------
struct Data {
    AVLNode node;
    int key = 0;
};

Data *data_of(AVLNode *node) {
    return reinterpret_cast<Data *>(
        reinterpret_cast<char *>(node) - offsetof(Data, node));
}

void init_data(Data *d, int key) {
    avl_init(&d->node);
    d->key = key;
}

AVLNode *tree_insert(AVLNode *root, Data *d) {
    if (!root) {
        return &d->node;
    }

    AVLNode *cur = root;
    while (true) {
        if (d->key < data_of(cur)->key) {
            if (!cur->left) {
                cur->left = &d->node;
                d->node.parent = cur;
                break;
            }
            cur = cur->left;
        } else {
            // allow equal keys on the right for simplicity
            if (!cur->right) {
                cur->right = &d->node;
                d->node.parent = cur;
                break;
            }
            cur = cur->right;
        }
    }
    return avl_fix(&d->node);
}

void collect_inorder(AVLNode *node, std::vector<int> *out) {
    if (!node) {
        return;
    }
    collect_inorder(node->left, out);
    out->push_back(data_of(node)->key);
    collect_inorder(node->right, out);
}

uint32_t real_height(AVLNode *node) {
    if (!node) {
        return 0;
    }
    return 1 + std::max(real_height(node->left), real_height(node->right));
}

// Returns false if any AVL/BST rule is broken.
bool check_invariants(AVLNode *node, AVLNode *parent) {
    if (!node) {
        return true;
    }
    // parent pointers must be consistent
    if (node->parent != parent) {
        return false;
    }
    // height field must match reality
    if (node->height != real_height(node)) {
        return false;
    }
    // balance factor must be -1, 0, or +1
    int bf = (int)real_height(node->left) - (int)real_height(node->right);
    if (bf < -1 || bf > 1) {
        return false;
    }
    // BST ordering
    if (node->left && data_of(node->left)->key > data_of(node)->key) {
        return false;
    }
    if (node->right && data_of(node->right)->key < data_of(node)->key) {
        return false;
    }
    return check_invariants(node->left, node) &&
           check_invariants(node->right, node);
}

} 

// -----------------------------------------------------------------------------
// TEST: Initialization + one insertion
// -----------------------------------------------------------------------------

TEST(AVL, InitSetsHeightToOne) {
    Data d;
    init_data(&d, 42);

    EXPECT_EQ(d.node.height, 1u);
    EXPECT_EQ(d.node.left, nullptr);
    EXPECT_EQ(d.node.right, nullptr);
    EXPECT_EQ(d.node.parent, nullptr);
}

TEST(AVL, InsertSingleNodeIsRoot) {
    Data a;
    init_data(&a, 10);

    AVLNode *root = tree_insert(nullptr, &a);

    EXPECT_EQ(root, &a.node);
    EXPECT_TRUE(check_invariants(root, nullptr));
}

// =============================================================================
// TEST: Insert causes left rotation
// =============================================================================

TEST(AVL, InsertAscendingTriggersLeftRotation) {
    Data n1, n2, n3;
    init_data(&n1, 1);
    init_data(&n2, 2);
    init_data(&n3, 3);

    AVLNode *root = nullptr;
    root = tree_insert(root, &n1);
    root = tree_insert(root, &n2);
    root = tree_insert(root, &n3);

    EXPECT_EQ(data_of(root)->key, 2);
    EXPECT_TRUE(check_invariants(root, nullptr));

    std::vector<int> keys;
    collect_inorder(root, &keys);
    EXPECT_EQ(keys, (std::vector<int>{1, 2, 3}));
}

// =============================================================================
// TEST: Insert triggers right rotation
// =============================================================================

TEST(AVL, InsertDescendingTriggersRightRotation) {
    Data n3, n2, n1;
    init_data(&n3, 3);
    init_data(&n2, 2);
    init_data(&n1, 1);

    AVLNode *root = nullptr;
    root = tree_insert(root, &n3);
    root = tree_insert(root, &n2);
    root = tree_insert(root, &n1);

    EXPECT_EQ(data_of(root)->key, 2);

    EXPECT_TRUE(check_invariants(root, nullptr));

    std::vector<int> keys;
    collect_inorder(root, &keys);
    EXPECT_EQ(keys, std::vector<int>{1, 2, 3}); 
}

// =============================================================================
// TEST: Simple case deletion 
// =============================================================================

TEST(AVL, DeleteLeaf) {
    // Build: insert 2, 1, 3  → root 2 with leaves 1 and 3
    Data n1, n2, n3;
    init_data(&n1, 1);
    init_data(&n2, 2);
    init_data(&n3, 3);

    AVLNode *root = nullptr;
    root = tree_insert(root, &n2);
    root = tree_insert(root, &n1);
    root = tree_insert(root, &n3);

    root = avl_del(&n1.node);

    EXPECT_TRUE(check_invariants(root, nullptr));

    std::vector<int> keys;
    collect_inorder(root, &keys);
    EXPECT_EQ(keys, (std::vector<int>{2, 3}));
}

// -----------------------------------------------------------------------------
// TEST: Hard case deletion
// -----------------------------------------------------------------------------
TEST(AVL, DeleteNodeWithTwoChildren) {
    std::vector<Data> nodes(7);
    AVLNode *root = nullptr;
    for (int i = 0; i < 7; ++i) {
        init_data(&nodes[i], i + 1);  
        root = tree_insert(root, &nodes[i]);
    }
    ASSERT_TRUE(check_invariants(root, nullptr));

    // delete 4
    root = avl_del(&nodes[3].node);

    EXPECT_TRUE(check_invariants(root, nullptr));

    std::vector<int> keys;
    collect_inorder(root, &keys);
    EXPECT_EQ(keys, (std::vector<int>{1, 2, 3, 5, 6, 7}));
}
