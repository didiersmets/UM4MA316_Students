#include "avl_tree.h"

#include <assert.h>
#include <stddef.h>
#include <stdlib.h>

static inline void *node_to_data(const struct avl_tree *t, struct avl_node *n)
{
    return (void *)((char *)n - t->offset);
}

static inline struct avl_node *data_to_node(const struct avl_tree *t, void *data)
{
    return (struct avl_node *)((char *)data + t->offset);
}

static inline int node_height(const struct avl_node *n)
{
    return n ? n->height : 0;
}

static inline int get_balance(const struct avl_node *n)
{
    if (!n)
        return 0;
    return node_height(n->right) - node_height(n->left);
}

static inline void update_height(struct avl_node *n)
{
    if (!n)
        return;
    int hl = node_height(n->left);
    int hr = node_height(n->right);
    n->height = 1 + (hl > hr ? hl : hr);
}

static struct avl_node *rotate_left(struct avl_node *a)
{
    struct avl_node *b = a->right;
    assert(b != NULL);
    a->right = b->left;
    b->left = a;
    update_height(a);
    update_height(b);
    return b;
}

static struct avl_node *rotate_right(struct avl_node *a)
{
    struct avl_node *b = a->left;
    assert(b != NULL);
    a->left = b->right;
    b->right = a;
    update_height(a);
    update_height(b);
    return b;
}

static struct avl_node *fix_balance(struct avl_node *n)
{
    int b = get_balance(n);

    if (b > 1) {
        if (get_balance(n->right) < 0)
            n->right = rotate_right(n->right);
        return rotate_left(n);
    }
    if (b < -1) {
        if (get_balance(n->left) > 0)
            n->left = rotate_left(n->left);
        return rotate_right(n);
    }
    return n;
}

static struct avl_node *insert_rec(struct avl_tree *t,
                                   struct avl_node *root,
                                   struct avl_node *new_node,
                                   const void *new_data)
{
    if (!root)
        return new_node;

    int c = t->cmp(new_data, node_to_data(t, root));
    if (c < 0) {
        root->left = insert_rec(t, root->left, new_node, new_data);
    } else if (c > 0) {
        root->right = insert_rec(t, root->right, new_node, new_data);
    } else {
        return root;
    }

    update_height(root);
    return fix_balance(root);
}

void avl_tree_initialize(struct avl_tree *t,
                         int (*cmp)(const void *, const void *),
                         int offset)
{
    assert(t != NULL && cmp != NULL && offset >= 0);
    t->root = NULL;
    t->cmp = cmp;
    t->offset = offset;
}

void *avl_tree_find(struct avl_tree *t, const void *data)
{
    assert(t != NULL && data != NULL);
    struct avl_node *cur = t->root;

    while (cur) {
        void *cur_data = node_to_data(t, cur);
        int c = t->cmp(data, cur_data);
        if (c == 0)
            return cur_data;
        cur = (c < 0) ? cur->left : cur->right;
    }
    return NULL;
}

void avl_tree_insert(struct avl_tree *t, void *data)
{
    assert(t != NULL && data != NULL);
    struct avl_node *n = data_to_node(t, data);
    n->left = NULL;
    n->right = NULL;
    n->height = 1;
    t->root = insert_rec(t, t->root, n, data);
}
