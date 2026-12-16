#include <assert.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

#include "../include/avl_tree_pcb.h"

struct user_data {

  int key;
  struct avl_pcb_node node;
};

static int compare_data(const void *a, const void *b) {

  const struct user_data *x = a;
  const struct user_data *y = b;
  return (x->key > y->key) - (x->key < y->key);
}

static int check_tree(struct avl_pcb_node *node, struct avl_pcb_node *parent,
                      int side, int *previous, int *first) {

  if (node == NULL) {
    return 0;
  }

  assert((node->pcb & ~(uintptr_t)7) == (uintptr_t)parent);
  assert(((node->pcb >> 2) & 1) == (uintptr_t)side);

  int left = check_tree(node->children[0], node, 0, previous, first);
  struct user_data *data = (struct user_data *)((char *)node - offsetof(struct user_data, node));

  assert(*first || *previous < data->key);
  *first = 0;
  *previous = data->key;

  int right = check_tree(node->children[1], node, 1, previous, first);
  assert(right - left >= -1 && right - left <= 1);
  assert((int)(node->pcb & 3) - 1 == right - left);
  return 1 + (left > right ? left : right);
}

int main(void) {

  struct avl_pcb_tree tree;
  avl_pcb_tree_initialize(&tree, compare_data, offsetof(struct user_data, node));
  assert(avl_pcb_tree_first(&tree) == NULL);

  struct user_data data[100];

  for (int i=0; i<100; i++) {
    data[i].key = (i * 37) % 100;
    avl_pcb_tree_insert(&tree, &data[i]);

    int previous = 0;
    int first = 1;
    check_tree(tree.root, NULL, 0, &previous, &first);
  }

  struct user_data *current = avl_pcb_tree_first(&tree);

  for (int i=0; i<100; i++) {
    struct user_data key = {.key = i};
    assert(avl_pcb_tree_find(&tree, &key) == current);
    assert(current != NULL && current->key == i);
    current = avl_pcb_tree_next(&tree, current);
  }
  assert(current == NULL);

  struct user_data missing = {.key = 100};
  assert(avl_pcb_tree_find(&tree, &missing) == NULL);

  struct user_data duplicate = {.key = 37};
  avl_pcb_tree_insert(&tree, &duplicate);
  assert(avl_pcb_tree_find(&tree, &duplicate) != &duplicate);

  printf("AVL tree with pcb: 100 values inserted and found in order\n");
  return 0;
}
