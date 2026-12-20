#include "priority_queue.h"

#include <assert.h>
#include <stdlib.h>

#define PQ_INITIAL_CAPACITY 16

static void swap(struct priority_queue *q, int pos1, int pos2) {
  if (pos1 == pos2)
    return;

  struct priority_data tmp = q->heap[pos1];
  q->heap[pos1] = q->heap[pos2];
  q->heap[pos2] = tmp;

  q->pos_in_heap[q->heap[pos1].id] = pos1;
  q->pos_in_heap[q->heap[pos2].id] = pos2;
}

static void sift_up(struct priority_queue *q, int pos) {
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

static void sift_down(struct priority_queue *q, int pos) {
  while (1) {
    int left = 2 * pos + 1;
    int right = 2 * pos + 2;
    int smallest = pos;

    if (left < q->size && q->heap[left].val < q->heap[smallest].val)
      smallest = left;
    if (right < q->size && q->heap[right].val < q->heap[smallest].val)
      smallest = right;

    if (smallest != pos) {
      swap(q, pos, smallest);
      pos = smallest;
    } else {
      break;
    }
  }
}

int priority_queue_init(struct priority_queue *q, int max_id) {
  assert(q != NULL && max_id >= 0);

  q->capacity = PQ_INITIAL_CAPACITY;
  q->size = 0;

  q->heap = malloc((size_t)q->capacity * sizeof(struct priority_data));
  if (!q->heap)
    return -1;

  q->pos_in_heap = malloc((size_t)(max_id + 1) * sizeof(int));
  if (!q->pos_in_heap) {
    free(q->heap);
    q->heap = NULL;
    q->capacity = 0;
    return -1;
  }

  for (int i = 0; i <= max_id; i++) {
    q->pos_in_heap[i] = -1;
  }

  return 0;
}

void priority_queue_fini(struct priority_queue *q) {
  if (!q)
    return;
  free(q->heap);
  free(q->pos_in_heap);
  q->heap = NULL;
  q->pos_in_heap = NULL;
  q->capacity = 0;
  q->size = 0;
}

void priority_queue_push(struct priority_queue *q, int id, float val) {
  assert(q != NULL && id >= 0);

  if (q->pos_in_heap[id] != -1) {
    priority_queue_update(q, id, val);
    return;
  }

  if (q->size >= q->capacity) {
    int new_cap = (q->capacity == 0) ? PQ_INITIAL_CAPACITY : 2 * q->capacity;
    struct priority_data *new_heap =
        realloc(q->heap, (size_t)new_cap * sizeof(struct priority_data));
    assert(new_heap != NULL);
    q->heap = new_heap;
    q->capacity = new_cap;
  }

  int pos = q->size++;
  q->heap[pos].id = id;
  q->heap[pos].val = val;
  q->pos_in_heap[id] = pos;

  sift_up(q, pos);
}

struct priority_data priority_queue_pop(struct priority_queue *q) {
  assert(q != NULL && q->size > 0);

  struct priority_data top = q->heap[0];
  q->pos_in_heap[top.id] = -1;
  q->size--;

  if (q->size > 0) {
    q->heap[0] = q->heap[q->size];
    q->pos_in_heap[q->heap[0].id] = 0;
    sift_down(q, 0);
  }

  return top;
}

void priority_queue_update(struct priority_queue *q, int key, float new_val) {
  assert(q != NULL && key >= 0);

  int pos = q->pos_in_heap[key];
  if (pos == -1)
    return;

  float old_val = q->heap[pos].val;
  q->heap[pos].val = new_val;

  if (new_val < old_val) {
    sift_up(q, pos);
  } else if (new_val > old_val) {
    sift_down(q, pos);
  }
}
