#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define INITIAL_CAPACITY 16

struct priority_data {
    int id;
    float val;
};

struct priority_queue {
    struct priority_data *heap;
    int capacity;
    int size;
    int *pos_in_heap;
};

int priority_queue_init(struct priority_queue *q, int max_id);
void priority_queue_dispose(struct priority_queue *q);
void priority_queue_push(struct priority_queue *q, int id, float val);
struct priority_data priority_queue_pop(struct priority_queue *q);
void priority_queue_update(struct priority_queue *q, int key, float new_val);

static void swap(struct priority_queue *q, int pos1, int pos2);
static void sift_up(struct priority_queue *q, int pos);
static void sift_down(struct priority_queue *q, int pos);

int main(void){
    struct priority_queue q;
    if(priority_queue_init(&q, 10) != 0){
        return 1;
    }

    priority_queue_push(&q, 0, 5.0f);
    priority_queue_push(&q, 1, 2.0f);
    priority_queue_push(&q, 2, 8.0f);
    priority_queue_push(&q, 3, 6.0f);

    // test priority updates (sift up and sift down)
    priority_queue_update(&q, 3, 1.0f);
    priority_queue_update(&q, 1, 9.0f);

    while(q.size > 0){
        struct priority_data item = priority_queue_pop(&q);
        printf("id = %d, val = %.2f\n", item.id, item.val);
    }

    priority_queue_dispose(&q);
    return 0;
}

int priority_queue_init(struct priority_queue *q, int max_id){
    q->heap = malloc(INITIAL_CAPACITY * sizeof(struct priority_data));
    if(q->heap == NULL){
        return -1;
    }

    q->pos_in_heap = malloc((max_id + 1) * sizeof(int));
    if(q->pos_in_heap == NULL){
        free(q->heap);
        return -1;
    }

    // pre-fill with -1 (id not in queue)
    memset(q->pos_in_heap, -1, (max_id + 1) * sizeof(int));
    q->capacity = INITIAL_CAPACITY;
    q->size = 0;
    return 0;
}

void priority_queue_dispose(struct priority_queue *q){
    free(q->heap);
    free(q->pos_in_heap);
}

static void swap(struct priority_queue *q, int pos1, int pos2){
    struct priority_data tmp = q->heap[pos1];
    q->heap[pos1] = q->heap[pos2];
    q->heap[pos2] = tmp;

    q->pos_in_heap[q->heap[pos1].id] = pos1;
    q->pos_in_heap[q->heap[pos2].id] = pos2;
}

static void sift_up(struct priority_queue *q, int pos){
    while(pos > 0){
        int parent = (pos - 1) / 2;
        if(q->heap[pos].val < q->heap[parent].val){
            swap(q, pos, parent);
            pos = parent;
        }else{
            break;
        }
    }
}

static void sift_down(struct priority_queue *q, int pos){
    while(1){
        int left = 2 * pos + 1;
        int right = 2 * pos + 2;
        int smallest = pos;

        if(left < q->size && q->heap[left].val < q->heap[smallest].val){
            smallest = left;
        }
        if(right < q->size && q->heap[right].val < q->heap[smallest].val){
            smallest = right;
        }
        if(smallest != pos){
            swap(q, pos, smallest);
            pos = smallest;
        }else{
            break;
        }
    }
}

void priority_queue_push(struct priority_queue *q, int id, float val){
    if(q->pos_in_heap[id] != -1){
        priority_queue_update(q, id, val);
        return;
    }

    if(q->size == q->capacity){
        int new_cap = q->capacity * 2;
        struct priority_data *new_heap = realloc(q->heap, new_cap * sizeof(struct priority_data));
        if(new_heap == NULL){
            return;
        }
        q->heap = new_heap;
        q->capacity = new_cap;
    }

    int pos = q->size;
    q->heap[pos].id = id;
    q->heap[pos].val = val;
    q->pos_in_heap[id] = pos;
    q->size++;

    sift_up(q, pos);
}

struct priority_data priority_queue_pop(struct priority_queue *q){
    if(q->size == 0){
        printf("Pop called on an empty priority queue\n");
        struct priority_data empty = {-1, 0.0f};
        return empty;
    }

    struct priority_data top = q->heap[0];
    q->pos_in_heap[top.id] = -1;
    q->size--;

    if(q->size > 0){
        q->heap[0] = q->heap[q->size];
        q->pos_in_heap[q->heap[0].id] = 0;
        sift_down(q, 0);
    }

    return top;
}

void priority_queue_update(struct priority_queue *q, int key, float new_val){
    int pos = q->pos_in_heap[key];
    if(pos == -1){
        return;
    }

    float old_val = q->heap[pos].val;
    q->heap[pos].val = new_val;

    if(new_val < old_val){
        sift_up(q, pos);
    }else if(new_val > old_val){
        sift_down(q, pos);
    }
}
