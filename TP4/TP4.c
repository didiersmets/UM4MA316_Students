#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>

struct priority_data {
    int id;
    float val ;
};

struct priority_queue {
    struct priority_data * heap ;
    int capacity ;
    int size ;
};

/* 1. Heaps and priority queues */

/* Exercice 1 */

int priority_queue_init ( struct priority_queue *q, int max_id) 
{
    if (max_id < 0) {
        return 0;
    }

    q->capacity = 10;
    q->size = 0;
    q->max_id = max_id;

    q->heap = malloc(q->capacity*sizeof *q->heap);

    if (q->heap == NULL) {
        q->capacity = 0;
        return 0;
    }

    q->pos_in_heap((max_id + 1)*sizeof *q->pos_in_heap);

    if (q->pos_in_heap == NULL) {
        free(q->heap);
        q->heap = NULL;
        q->capacity = 0;
        return 0;
    }

    for (int i = 0; i <= max_id; i++) {
        q->pos_in_heap[i] = -1;
    }
    return 1;
}

void priority_queue_push ( struct priority_queue *q, int id , float val )
{
    if (id < 0 || id > q->max_id) {
        return;
    }

    if (q->pos_in_heap[id] != -1) {
        return;
    }

    if (q->size == q->capacity) {
        int new_capacity = q->capacity*2;

        struct priority_data *new_heap = reallloc(q->heap, new_capacity*sizeof *q->heap);

        if (new_heap == NULL) {
            return;
        }

        q->heap = new_heap;
        q->capacity = new_capacity;
    }

    int pos = q->size;

    q->heap[pos].id = id;
    q->heap[pos].val = val;
    q->pos_in_heap[id] = pos;
    q->size++;

    sift_up(q, pos);
}

struct priority_data priority_queue_pop ( struct priority_queue *q)
{
    struct priority_data result = q->heap[0];

    if (q->size == 0) {
        return result;
    }

    result = q->heap[0];
    q->pos_in_heap[result.id] = -1;

    q->size--;

    if (q->size > 0) {
        q->heap[0] = q->heap[q->size];
        q->pos_in_heap[q->heap[0].id] = 0;
        sift_down(q, 0);
    }
    return result;
}

static void swap ( struct priority_queue *q, int pos1 , int pos2 )
{
    struct priority_data temp = q->heap[pos1];

    q->heap[pos1] = q->heap[pos2];
    q->heap[pos2] = temp;

    q->pos_in_heap[q->heap[pos1].id] = pos1;
    q->pos_in_heap[q->heap[pos2].id] = pos2;
}

static void sift_up ( struct priority_queue *q, int pos )
{
    while (pos > 0) {
        int parent = (pos - 1) / 2;

        if (q->heap[pos].val < q->heap[parent].val) {

            swap(q, pos, parent);
            pos = parent;
        } else {
            break;
        }
    }
}

static void sift_down ( struct priority_queue *q, int pos )
{
    while (1) {

        int left = 2*pos + 1;
        int right = 2*pos + 2;
        int smallest = pos;

        if (left < q->size && q->heap[left].val < q->heap[smallest].val) {
            smallest = left;
        }

        if (right < q->size && q->heap[right].val < q->heap[smallest].val) {
            smallest = right;
        }

        if (smallest == pos) {
            break;
        }

        swap(q, pos, smallest);
        pos = smallest
    }
}

/* Exercice 2 */

void priority_queue_update ( struct priority_queue *q, int key , float new_val )
{
    if (key < 0 || key > q->max_id) {
        return;
    }

    int pos = q->pos_in_heap[key];

    if (pos == -1) {
        return;
    }

    float ald_val = q->heap[pos].val;
    q->heap[pos].val = new_val;

    if (new_val < old_val) {
        sift_up(q, pos);
    } else {
        sift_down(q, pos);
    }
}

struct priority_queue {
    struct priority_data * heap ;
    int capacity ;
    int size ;
    int * pos_in_heap ;
};

int priority_queue_init ( struct priority_queue *q, int max_id )
{
    struct priority_data temp;

    temp = q->heap[pos1];
    q->heap[pos1] = q->heap[pos2];
    q->heap[pos2] = temp;

    q->pos_in_heap[q->heap[pos1].id] = pos1;
    q->pos_in_heap[q->heap[pos2].id] = pos2;
}

void priority_queue_destroy(struct priority_queue *q)
{
    free(q->heap);
    free(q->pos_in_heap);

    q->heap = NULL;
    q->pos_in_heap = NULL;
    q->capacity = 0;
    q->size = 0;
    q->max_id = -1;
}

/* 2. (Intrusive) AVL trees */

struct avl_node {
    struct avl_node * left ;
    struct avl_node * right ;
    int height ;
};

struct avl_tree {
    struct avl_node * root ;
    int (* cmp )( const void *, const void *);
    int offset ;
};

struct user_data {

    struct avl_node {
        struct ald_node *left;
        struct avl_node *right;
        int height;
    }

    struct avl_tree {
        struct ald_node *root;
        int (*cmp)(const void *, const void *);
        int offset;
    }
};

/* recuperer donnees depuis un noeud */
static void *node_to_data (struct avl_tree *t, struct avl_node *node) 
{
    return (char *)node - t->offset;
}

/* hauteur noeud */
static int height (struct avl_node *node)
{
    return node ? node->height : 0;
}

/* mise a jour hauteur */
static void update_height (struct avl_node *node)
{
    int left = height(node->left);
    int right = height(node->right);
    node->height = 1 + (left > right ? left : right);
}

/* equilibre */
static struct balance_factor (struct avl_node *node)
{
    retrun height(node->left) - height(node->right);
}

/* rotation droite*/
static struct avl_node *rotate_right (struct avl_node *y)
{
    struct avl_node *x = y->left;
    struct avl_node *temp = x->right;

    x-> right = y;
    y->left = temp;

    update_height(y);
    update_height(x);

    return x;
}

/* rotation gauche */
static struct avl_node *rotate_left (struct avl_node *x)
{
    struct avl_node *y = x->right;
    struct avl_node *temp = y->left;

    y->left = x;
    x-> right = temp;

    update_height(x);
    update_height(y);

    return y;
}

/* equilibrage noeud */
static struct avl_node *rebalance (struct avl_node *node)
{
    update_height(node);

    int balance = balance_factor(node);

    if (balance > 1) {

        if (balance_factor(node->left) < 0) {
            node->left = rotate_left(node->left);

        }
        return rotate_right(node);
    }

    if (balance < -1) {

        if (balance_factor(node->right) > 0) {
            node->right = rotate_right(node->right);
        }

        return rotate_left(node);
    }
    return node;
}

/* insertion */
static struct avl_node *insert_rec(struct avl_tree *t, 
    struct avl_node *root, void *data)
{
    if (root == NULL) {
        struct avl_node *node = (struct avl_node *)((char *)data + t->offset);

        node->left = NULL;
        node->right = NULL;
        node->height = 1;

        return node;
    }

    int cmp = t->cmp(data, node_to_data(t, root));

    if (cmp < 0) {
        root->left = insert_rec(t, root->left, data)
    } else if {
        root->right = insert_rec(t, root->right, data)
    } else {
        return root;
    }

    return rebalance(root);
}

void avl_tree_initialize ( struct avl_tree *t, 
    int (* cmp )( const void *, const void *), int offset )
{
    t->root = NULL;
    t->cmp = cmp;
    t->offset = offset;
}

/* Exercice 1 */

void * avl_tree_find ( struct avl_tree *t, const void * data )
{
    struct avl_node *current = t->root;

    while (current != NULL) {
        void *current_data = node_to_data(t, current);

        int cmp = t->cmp(data, current_data);

        if (cmp == 0) {
            return current_data;
        }

        if (cmp < 0) {
            current = current->left;
        } else {
            current = current->right;
        }
    }
    return NULL;
}

void avl_tree_insert ( struct avl_tree *t, void * data )
{
    t->root = insert_rec(t, t->root, data);
}

/* Exercice 2 */

struct avl_node {
    struct avl_node * children [2];
    uintptr_t pcb;
};