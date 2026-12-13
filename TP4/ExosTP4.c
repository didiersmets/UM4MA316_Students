#include<stdio.h>
#include<stdlib.h>

struct priority_data{
    int id;
    float val;
};

struct priority_queue{
    struct priority_data * heap;
    int capacity;
    int size;
};


static void swap(struct priority_queue * q, int pos1, int pos2){
    struct priority_data tmp = q->heap[pos1];
    q->heap[pos1] = q->heap[pos2];
    q->heap[pos2] = tmp;
}

static void sift_up(struct priority_queue * q, int pos){
    for (int k = pos; (heap[k].val > heap[(k-1)/2].val)&&(k>=0), k = (k-1)/2){
        parent = (k-1)/2;
        swap(q,k,parent);
    }
}

static void sift_down(struct priority_queue * q, int pos){
    if (q->size < 2){
        printf("---- Rien à faire ----");
    }
    int i = pos;
    while((2*i+1 <= q->size-1)&&(2*i+2 <= q->size-1)){
    /*if ((2*i+1 > q->size-1)||(2*i+2 > q->size-1)){
        swap(q,i,q->size-1);
    }*/
        val1 = q->heap[2*i+1];
        val2 = q->heap[2*i+2];
        if (val1<val2){
            int pos_prime = 2*i+1;
        }else{
            int pos_prime = 2*i+2;
        }
        swap(q,i,pos_prime)
        i = pos_prime;
    }
    swap(q,i,q->size-1);

}



int priority_queue_init(struct priority_queue * q){
    if !q { return -1}
    int N = 100;
    q->size = 0;
    q->capacity = N;
    q->heap = malloc(capacity * sizeof(struct priority_data));
}

void priority_queue_push(struct priority_queue * q, int id, float val){
    struct priority_data prio_dat;
    prio_dat.id = id;
    prio_dat.val = val;
    if (q->size == q->capacity){
        q->capacity = 2 * q->capacity;
    }
    q->heap[q->size] = prio_dat;
    sift_up(q,q->size);
    q->size++;
}

struct priority_data priority_queue_pop(struct priority_queue *q)
{
    if (q->size == 0) {
        struct priority_data none = { -1, 0.0f };  
        return none;
    }
    struct priority_data top = q->heap[0];          
    q->size--;                                      
    q->heap[0] = q->heap[q->size];                  
    sift_down(q, 0);                                
    return top;
}



void priority_queue_update(struct priority_queue *q, int key, float new_val)
{
    int pos = q->pos_in_heap[key];          
    if (pos < 0) return;                    

    q->heap[pos].val = new_val;            
    sift_up(q, pos);                        
    sift_down(q, q->pos_in_heap[key]);
}









/*     Part 2: AVL TREES     */

void avl_tree_initialize(struct avl_tree *t,
                         int (*cmp)(const void *, const void *),
                         int offset)
{
    t->root = NULL;      /* arbre vide */
    t->cmp = cmp;        /* fonction de comparaison de deux structs utilisateur */
    t->offset = offset;  /* offsetof(struct user_data, node) */
}

void *avl_tree_find(struct avl_tree *t, const void *data)
{
    struct avl_node *n = t->root;
    while (n != NULL) {
        void *cur = (char *)n - t->offset;      /* nœud -> donnée utilisateur */
        int c = t->cmp(data, cur);
        if (c == 0)
            return cur;                         /* trouvé */
        n = (c < 0) ? n->left : n->right;       /* sinon on descend */
    }
    return NULL;                                /* absent */
}