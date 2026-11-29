#include <stdlib.h>
#include <stdio.h>
#include "priority_queue.h"


static void swap(struct priority_queue *q, int pos1, int pos2) {
    struct priority_data buf = q->heap[pos1];
    q->heap[pos1] = q->heap[pos2];
    q->heap[pos2] = buf;

    puts("1 swap !");

    q->pos_in_heap[q->heap[pos1].id] = pos1;
    q->pos_in_heap[q->heap[pos2].id] = pos2;
}

static void sift_up(struct priority_queue *q, int pos) {
    int index_parent = pos/2;
    while (pos < q->size && q->heap[pos].id > q->heap[index_parent].id) {
	swap(q, pos, index_parent);
	sift_up(q, index_parent);
    }
}

static void sift_down(struct priority_queue *q, int pos) {


    int index_left_child = 2 * pos;
    int index_right_child = 2 * pos + 1;
    int largest;
    
    if (index_left_child < q->size && q->heap[pos].id < q->heap[index_left_child].id) {
	largest = index_left_child;
    } else {
	largest = pos;
    }
    if (index_right_child < q->size && q->heap[largest].id < q->heap[index_right_child].id) {
	largest = index_right_child;
    }
    if (pos != largest) {
	swap(q, pos, largest);
	sift_down(q, largest);
    }
}

int priority_queue_init(struct priority_queue *q, int max_id) {
    q->pos_in_heap = malloc(sizeof(int) * (max_id + 1));
    for (size_t i = 0 ; i < max_id  + 1 ; i++) {
	q->pos_in_heap[i] = -1;
    }
    q->capacity = max_id + 1;
    q->size = 0;
    q->heap = malloc(sizeof(struct priority_data) * (max_id + 1));
    return 0;
}

void priority_queue_push(struct priority_queue *q, int id, float val) {
    if (q->size >= q->capacity) {
	printf("Maximum capacity reached, can not push !\n");
    } 
    q->size += 1;
    
    int pos = q->size - 1;
    q->heap[pos].id = id;
    q->heap[pos].val = val;
    q->pos_in_heap[id] = pos;

    sift_up(q, pos);
}

struct priority_data priority_queue_pop(struct priority_queue *q) {

    if (q->size == 0) {
	printf("Priority queue empty: nothing to pop !\n");
	exit(1);
    }

    struct priority_data max = q->heap[0];
    q->pos_in_heap[q->heap[0].id] = -1;
    q->heap[0] = q->heap[q->size];
    q->pos_in_heap[q->heap[0].id] = 0;
    q->size -= 1;

    sift_down(q, 0);

    return max;
}


