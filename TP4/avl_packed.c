#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include <stdint.h>

struct avl_node {
    struct avl_node *children[2];
    uintptr_t pcb;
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

static struct avl_node *parent(struct avl_node *node){
    return (struct avl_node *)(node->pcb & ~(uintptr_t)7);
}

static int balance(struct avl_node *node){
    return (int)(node->pcb & 3)-1;
}

static int child_side(struct avl_node *node){
    return (node->pcb >> 2) & 1;
}

static void set_balance(struct avl_node *node, int b){
    node->pcb = (node->pcb & ~(uintptr_t)3) | (uintptr_t)(b+1);
}

static void set_parent(struct avl_node *node, struct avl_node *p, int side){
    node->pcb = (node->pcb & 3) | (uintptr_t)p | ((uintptr_t)side << 2);
}

static void attach(struct avl_tree *t, struct avl_node *p, int side, struct avl_node *node){
    if(p == NULL) t->root = node;
    else p->children[side] = node;

    if(node != NULL) set_parent(node, p, side);
}

static struct avl_node *rotate(struct avl_tree *t, struct avl_node *x, int d){
    struct avl_node *y = x->children[d];
    struct avl_node *p = parent(x);
    int side = child_side(x);

    attach(t, x, d, y->children[1-d]);
    attach(t, y, 1-d, x);
    attach(t, p, side, y);

    return y;
}


void *avl_tree_find(struct avl_tree *t, const void *data){
    struct avl_node *node = t->root;

    while(node != NULL){
        void *current = node_to_data(t, node);
        int c = t->cmp(data, current);

        if(c == 0) return current;

        if(c < 0) node = node->children[0];
        else node = node->children[1];
    }
    return NULL;
}



void avl_tree_insert(struct avl_tree *t, void *data){
    struct avl_node *x = t->root;
    struct avl_node *p = NULL;
    int side = 0;

    while(x != NULL){
        int c = t->cmp(data, node_to_data(t, x));

        if(c == 0) return;

        p = x;
        side = (c > 0);
        x = x->children[side];
    }

    x = data_to_node(t, data);

    x->children[0] = NULL;
    x->children[1] = NULL;
    x->pcb = 1;

    attach(t, p, side, x);

    while(p != NULL){
        int b = balance(p);

        if(child_side(x) == 0) b--;
        else b++;

        if(b == 0){
            set_balance(p, 0);
            break;
        }

        if(b == -1 || b == 1){
            set_balance(p, b);

            x = p;
            p = parent(p);
            continue;
        }

        int d = (b > 0);
        int s = d ? 1 : -1;

        x = p;
        struct avl_node *y = x->children[d];

        if(balance(y) == s){
            rotate(t, x, d);

            set_balance(x, 0);
            set_balance(y, 0);
        }
        else{
            struct avl_node *z = y->children[1-d];
            int bz = balance(z);

            rotate(t, y, 1-d);
            rotate(t, x, d);

            set_balance(x, bz == s ? -s : 0);
            set_balance(y, bz == -s ? s : 0);
            set_balance(z, 0);
        }
        break;
    }
}

static struct avl_node *avl_first(struct avl_tree *t){
    struct avl_node *node = t->root;

    if(node == NULL) return NULL;

    while(node->children[0] != NULL){
        node = node->children[0];
    }

    return node;
}

static struct avl_node *avl_next(struct avl_node *node){
    if(node->children[1] != NULL){
        node = node->children[1];

        while(node->children[0] != NULL){
            node = node->children[0];
        }
        return node;
    }

    while(parent(node) != NULL && child_side(node) == 1){
        node = parent(node);
    }
    return parent(node);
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

static void print_tree(struct avl_tree *t){
    struct avl_node *node = avl_first(t);

    while(node != NULL){
        struct user_data *data = node_to_data(t, node);

        printf("%d ", data->key);

        node = avl_next(node);
    }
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
    print_tree(&t);
    printf("\n");

    printf("Root balance: %d\n", balance(t.root));

    struct user_data *root = node_to_data(&t, t.root);
    printf("Root: %d\n", root->key);

    struct user_data target;
    target.key = 25;

    if(avl_tree_find(&t, &target) != NULL) printf("Found 25\n");

    target.key = 100;

    if(avl_tree_find(&t, &target) == NULL) printf("100 not found\n");

    return 0;
}