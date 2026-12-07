#include "avl.h"

void avl_tree_initialize(struct avl_tree *t, int (*cmp)(const void *, const void *), int offset) {
    t->root = NULL;
    t->cmp = cmp;
    t->offset = offset;
}

static void *node_to_data(struct avl_tree *t, struct avl_node *n) {
    return (char *)n - t->offset;
}

static struct avl_node *data_to_node(struct avl_tree *t, void *data) {
    return (struct avl_node *)((char *)data + t->offset);
}

void *avl_tree_find(struct avl_tree *t, const void *data) {
    struct avl_node *cur = t->root;
    while (cur != NULL) {
        int c = t->cmp(data, node_to_data(t, cur));
        if (c == 0) {
            return node_to_data(t, cur);
        }
        cur = (c < 0) ? cur->left : cur->right;
    }
    return NULL;
}

static int height(struct avl_node *n) {
    return n == NULL ? 0 : n->height;
}

static void update_height(struct avl_node *n) {
    int hl = height(n->left), hr = height(n->right);
    n->height = 1 + (hl > hr ? hl : hr);
}

static int balance(struct avl_node *n) {
    return height(n->left) - height(n->right);
}

static struct avl_node *rotate_right(struct avl_node *y) {
    struct avl_node *x = y->left;
    y->left = x->right;
    x->right = y;
    update_height(y);
    update_height(x);
    return x;
}

static struct avl_node *rotate_left(struct avl_node *x) {
    struct avl_node *y = x->right;
    x->right = y->left;
    y->left = x;
    update_height(x);
    update_height(y);
    return y;
}

static struct avl_node *rebalance(struct avl_node *n) {
    update_height(n);
    int b = balance(n);
    if (b > 1) {
        if (balance(n->left) < 0)
            n->left = rotate_left(n->left);
        return rotate_right(n);
    }
    if (b < -1) {
        if (balance(n->right) > 0)
            n->right = rotate_right(n->right);
        return rotate_left(n);
    }
    return n;
}

static struct avl_node *insert_rec(struct avl_tree *t, struct avl_node *n, struct avl_node *new_node) {
    if (n == NULL){ 
        return new_node;
    }
    int c = t->cmp(node_to_data(t, new_node), node_to_data(t, n));
    if (c < 0) {
        n->left  = insert_rec(t, n->left,  new_node);
    }
    else if (c > 0) {
        n->right = insert_rec(t, n->right, new_node);
    }
    else {
        return n;
    }
    return rebalance(n);
}

void avl_tree_insert(struct avl_tree *t, void *data) {
    struct avl_node *new_node = data_to_node(t, data);
    new_node->left = NULL;
    new_node->right = NULL;
    new_node->height = 1;
    t->root = insert_rec(t, t->root, new_node);
}