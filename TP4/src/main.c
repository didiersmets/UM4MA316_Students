#include <stdio.h>
#include <stddef.h>
#include "avl.h"

struct number {
    int val;
    struct avl_node node;
};

static int cmp_number(const void *a, const void *b) {
    const struct number *na = a, *nb = b;
    return na->val - nb->val;
}

static void print_tree(struct avl_tree *t, struct avl_node *n) {
    if (n == NULL) {
        return;
    }
    print_tree(t, n->left);
    struct number *x = (struct number *)((char *)n - t->offset);
    printf("%d (h=%d)\n", x->val, n->height);
    print_tree(t, n->right);
}

int main(void) {
    struct avl_tree t;
    avl_tree_initialize(&t, cmp_number, offsetof(struct number, node));

    struct number nums[5];
    for (int i = 0; i < 5; i++) {
        nums[i].val = i + 1;
    }
    
    print_tree(&t, t.root);
    printf("root height = %d\n", t.root->height);

    struct number key;
    key.val = 3;
    printf("find 3: %s\n", avl_tree_find(&t, &key) ? "found" : "not found");
    key.val = 10;
    printf("find 10: %s\n", avl_tree_find(&t, &key) ? "found" : "not found");
    return 0;
}