#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>

struct avl_node {
    struct avl_node *left;
    struct avl_node *right;
    int height;
};

struct avl_tree {
    struct avl_node *root;
    int (*cmp)(const void *, const void *);
    int offset;
};


void avl_tree_initialize(struct avl_tree *t, int (*cmp)(const void *, const void *), int offset){
    t->root = NULL;
    t->cmp = cmp;
    t->offset = offset;
}

static void *node_to_data(struct avl_tree *t, struct avl_node *node){
    return (char *)node - t->offset;
}

static struct avl_node *data_to_node(struct avl_tree *t, void *data){
    return (struct avl_node *)((char *)data + t->offset);
}

static int height(struct avl_node *node){
    if(node == NULL) return 0;

    return node->height;
}

static void update_height(struct avl_node *node){
    int hl = height(node->left);
    int hr = height(node->right);

    if(hl > hr) node->height = hl+1;
    else node->height = hr+1;
}

static int balance(struct avl_node *node){
    return height(node->right)-height(node->left);
}

static struct avl_node *rotate_right(struct avl_node *x){
    struct avl_node *y = x->left;

    x->left = y->right;
    y->right = x;

    update_height(x);
    update_height(y);

    return y;
}

static struct avl_node *rotate_left(struct avl_node *x){
    struct avl_node *y = x->right;

    x->right = y->left;
    y->left = x;

    update_height(x);
    update_height(y);

    return y;
}


static struct avl_node *rebalance(struct avl_node *node){
    update_height(node);

    int b = balance(node);

    if(b < -1){
        if(balance(node->left) > 0) node->left = rotate_left(node->left);

        return rotate_right(node);
    }

    if(b > 1){
        if(balance(node->right) < 0) node->right = rotate_right(node->right);

        return rotate_left(node);
    }

    return node;
}

void *avl_tree_find(struct avl_tree *t, const void *data){
    struct avl_node *node = t->root;

    while(node != NULL){
        void *current = node_to_data(t, node);
        int c = t->cmp(data, current);

        if(c == 0) return current;

        if(c < 0) node = node->left;
        else node = node->right;
    }
    return NULL;
}

static struct avl_node *insert(struct avl_tree *t, struct avl_node *root, void *data){
    if(root == NULL){
        struct avl_node *node = data_to_node(t, data);

        node->left = NULL;
        node->right = NULL;
        node->height = 1;

        return node;
    }

    int c = t->cmp(data, node_to_data(t, root));

    if(c < 0){
        root->left = insert(t, root->left, data);
    }
    else if(c > 0){
        root->right = insert(t, root->right, data);
    }
    else{
        return root;
    }
    return rebalance(root);
}

void avl_tree_insert(struct avl_tree *t, void *data){
    t->root = insert(t, t->root, data);
}

struct user_data {
    int key;
    struct avl_node node;
};

static int compare(const void *a, const void *b){
    const struct user_data *x = a;
    const struct user_data *y = b;

    if(x->key < y->key) return -1;

    if(x->key > y->key) return 1;

    return 0;
}

static void print_tree(struct avl_tree *t, struct avl_node *node){
    if(node == NULL) return;

    print_tree(t, node->left);

    struct user_data *data = node_to_data(t, node);
    printf("%d ", data->key);

    print_tree(t, node->right);
}

int main(void){
    struct avl_tree t;

    avl_tree_initialize(&t, compare, offsetof(struct user_data, node));

    struct user_data data[7];

    int keys[7] = {10, 20, 30, 40, 50, 25, 5};

    for(int i = 0; i < 7; i++){
        data[i].key = keys[i];
        avl_tree_insert(&t, &data[i]);
    }

    printf("Tree: ");
    print_tree(&t, t.root);
    printf("\n");

    printf("Height: %d\n", t.root->height);

    struct user_data *root = node_to_data(&t, t.root);
    printf("Root: %d\n", root->key);

    struct user_data target;
    target.key = 25;

    if(avl_tree_find(&t, &target) != NULL) printf("Found 25\n");

    target.key = 100;

    if(avl_tree_find(&t, &target) == NULL) printf("100 not found\n");

    return 0;
}