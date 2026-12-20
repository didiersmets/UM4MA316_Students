#include "avl_tree_pcb.h"

#include <assert.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct int_entry {
  int key;
  struct avl_node node;
};

static int cmp_int(const void *a, const void *b) {
  int ka = ((const struct int_entry *)a)->key;
  int kb = ((const struct int_entry *)b)->key;
  return (ka > kb) - (ka < kb);
}

static int verify_pcb_tree(const struct avl_tree *t, const struct avl_node *n,
                           const struct avl_node *expected_parent,
                           int expected_side, int *has_prev, int *prev_key,
                           int *count) {
  if (!n)
    return 0;

  const struct avl_node *p =
      (const struct avl_node *)(n->pcb & ~(uintptr_t)0x7);
  int side = (int)((n->pcb >> 2) & 0x1);
  int bal = (int)(n->pcb & 0x3) - 1;

  assert(p == expected_parent);
  if (expected_parent != NULL)
    assert(side == expected_side);

  int hl = verify_pcb_tree(t, n->children[0], n, 0, has_prev, prev_key, count);

  const struct int_entry *cur =
      (const struct int_entry *)((const char *)n - t->offset);
  if (*has_prev)
    assert(*prev_key < cur->key);
  *has_prev = 1;
  *prev_key = cur->key;
  (*count)++;

  int hr = verify_pcb_tree(t, n->children[1], n, 1, has_prev, prev_key, count);

  assert(hr - hl == bal);
  assert(bal >= -1 && bal <= 1);
  return 1 + (hl > hr ? hl : hr);
}

int main(void) {
  const int N = 30000;
  struct int_entry *arr = malloc((size_t)N * sizeof(*arr));
  assert(arr != NULL);
  for (int mode = 0; mode < 4; mode++) {
    struct avl_tree tree;
    avl_tree_initialize(&tree, cmp_int, (int)offsetof(struct int_entry, node));

    for (int i = 0; i < N; i++) {
      if (mode == 0)
        arr[i].key = i;
      else if (mode == 1)
        arr[i].key = N - 1 - i;
      else if (mode == 2)
        arr[i].key = (i % 2 == 0) ? i / 2 : (N - 1 - i / 2);
      else
        arr[i].key = (int)((unsigned)(i * 2654435761u) & 0x7FFFFFFF);
      avl_tree_insert(&tree, &arr[i]);
    }

    int has_prev = 0, prev_key = 0, count = 0;
    int h = verify_pcb_tree(&tree, tree.root, NULL, 0, &has_prev, &prev_key,
                            &count);

    for (int i = 0; i < N; i++) {
      struct int_entry q = {.key = arr[i].key};
      struct int_entry *res = avl_tree_find(&tree, &q);
      assert(res != NULL && res->key == arr[i].key);
    }
    int traversed = 0;
    int last = -1;
    for (struct int_entry *e = avl_tree_first(&tree); e != NULL;
         e = avl_tree_next(&tree, e)) {
      if (traversed > 0)
        assert(e->key > last);
      last = e->key;
      traversed++;
    }
    assert(traversed == count);
    printf("Mode %d OK : %d noeuds, hauteur = %d, parcours iteratif verifie.\n",
           mode, count, h);
  }

  free(arr);
  printf("Tous les tests de avl_tree_pcb ont reussi\n");
  return 0;
}
