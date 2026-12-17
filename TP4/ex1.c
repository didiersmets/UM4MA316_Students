#include <stdio.h>
#include <stdlib.h>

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

int priority_queue_init(struct priority_queue *q, int max_id){
    q->heap = NULL;
    q->capacity = 0;
    q->size = 0;

    q->pos_in_heap = malloc((max_id+1)*sizeof(int));

    if(q->pos_in_heap == NULL) return -1;

    for(int i = 0; i <= max_id; i++){
        q->pos_in_heap[i] = -1;
    }

    return 0;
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
        int parent = (pos-1)/2;

        if(q->heap[parent].val <= q->heap[pos].val)
            break;

        swap(q, parent, pos);
        pos = parent;
    }
}

static void sift_down(struct priority_queue *q, int pos){
    while(2*pos+1 < q->size){
        int left = 2*pos+1;
        int right = 2*pos+2;
        int min = left;

        if(right < q->size && q->heap[right].val < q->heap[left].val){
            min = right;
        }

        if(q->heap[pos].val <= q->heap[min].val) break;

        swap(q, pos, min);
        pos = min;
    }
}

void priority_queue_push(struct priority_queue *q, int id, float val){
    if(q->pos_in_heap[id] != -1) return;
    if(q->capacity == q->size){
        int capacity;
        if(q->capacity == 0) capacity = 1;
        else capacity = 2*q->capacity;

        struct priority_data *tmp = realloc(q->heap, capacity*sizeof(struct priority_data));

        if(tmp == NULL) return;

        q->heap = tmp;
        q->capacity = capacity;
    }

    struct priority_data new;
    new.id = id;
    new.val = val;

    q->heap[q->size] = new;
    q->pos_in_heap[id] = q->size;
    q->size++;

    sift_up(q, q->size-1);
}

struct priority_data priority_queue_pop(struct priority_queue *q){
    if(q->size == 0){
        struct priority_data empty = {-1, 0};
        return empty;
    }

    struct priority_data data = q->heap[0];

    q->pos_in_heap[data.id] = -1;
    q->size--;

    if(q->size > 0){
        q->heap[0] = q->heap[q->size];
        q->pos_in_heap[q->heap[0].id] = 0;

        sift_down(q, 0);
    }

    return data;
}

void priority_queue_update(struct priority_queue *q, int key, float new_val){
    int pos = q->pos_in_heap[key];

    if(pos == -1) return;

    float old_val = q->heap[pos].val;
    q->heap[pos].val = new_val;

    if(new_val < old_val){
        sift_up(q, pos);
    }
    else if(new_val > old_val){
        sift_down(q, pos);
    }
}

int main(void){
    struct priority_queue q;
    if(priority_queue_init(&q, 4) != 0) return 1;

    priority_queue_push(&q, 0, 5);
    priority_queue_push(&q, 1, 3);
    priority_queue_push(&q, 2, 8);
    priority_queue_push(&q, 3, 1);
    priority_queue_push(&q, 4, 6);

    priority_queue_update(&q, 2, 0.5);
    priority_queue_update(&q, 3, 9);

    while(q.size > 0){
        struct priority_data data = priority_queue_pop(&q);
        printf("id = %d, val = %f\n", data.id, data.val);
    }

    free(q.heap);
    free(q.pos_in_heap);

    return 0;
}

