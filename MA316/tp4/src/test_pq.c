#include "priority_queue.h"

#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

static void check_heap_invariants(const struct priority_queue *q, int max_id) {
  int count_in_table = 0;
  for (int id = 0; id <= max_id; id++) {
    int pos = q->pos_in_heap[id];
    if (pos != -1) {
      assert(pos >= 0 && pos < q->size);
      assert(q->heap[pos].id == id);
      count_in_table++;
    }
  }
  assert(count_in_table == q->size);

  for (int i = 0; i < q->size; i++) {
    int left = 2 * i + 1;
    int right = 2 * i + 2;
    if (left < q->size)
      assert(q->heap[i].val <= q->heap[left].val);
    if (right < q->size)
      assert(q->heap[i].val <= q->heap[right].val);
  }
}

int main(void) {
  struct priority_queue q;
  const int max_id = 1000;
  assert(priority_queue_init(&q, max_id) == 0);

  priority_queue_push(&q, 0, 5.0f);
  priority_queue_push(&q, 1, 2.0f);
  priority_queue_push(&q, 2, 8.0f);
  priority_queue_push(&q, 3, 1.5f);
  check_heap_invariants(&q, max_id);

  priority_queue_update(&q, 2, 0.5f);
  check_heap_invariants(&q, max_id);

  priority_queue_update(&q, 3, 10.0f);
  check_heap_invariants(&q, max_id);

  printf("Extraction (ordre croissant attendu) :\n");
  float prev = -1e30f;
  while (q.size > 0) {
    struct priority_data d = priority_queue_pop(&q);
    printf("  id=%d, val=%.2f\n", d.id, d.val);
    assert(d.val >= prev);
    prev = d.val;
    check_heap_invariants(&q, max_id);
  }

  srand(42);
  for (int i = 0; i <= max_id; i++) {
    priority_queue_push(&q, i, (float)(rand() % 10000) / 10.0f);
  }
  check_heap_invariants(&q, max_id);

  for (int k = 0; k < 2000; k++) {
    int id = rand() % (max_id + 1);
    float nv = (float)(rand() % 10000) / 10.0f;
    priority_queue_update(&q, id, nv);
  }
  check_heap_invariants(&q, max_id);

  prev = -1e30f;
  while (q.size > 0) {
    struct priority_data d = priority_queue_pop(&q);
    assert(d.val >= prev);
    prev = d.val;
  }
  check_heap_invariants(&q, max_id);

  priority_queue_fini(&q);
  printf("Tous les tests de priority_queue ont reussi\n");
  return 0;
}
