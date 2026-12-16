#include <assert.h>
#include <stddef.h>
#include <stdio.h>

#include "../include/avl_tree.h"

struct user_data {

  int key;
  struct avl_node node;
};

static int compare_data(const void *a, const void *b) {

  const struct user_data *x = a;
  const struct user_data *y = b;
  return (x->key > y->key) - (x->key < y->key);
}

static int check_tree(struct avl_node *node, int *previous, int *first) {

  if (node == NULL) {
    return 0;
  }

  int left = check_tree(node->left, previous, first);
  struct user_data *data = (struct user_data *)((char *)node - offsetof(struct user_data, node));

  assert(*first || *previous < data->key);
  *first = 0;
  *previous = data->key;

  int right = check_tree(node->right, previous, first);
  assert(left - right >= -1 && left - right <= 1);
  assert(node->height == 1 + (left > right ? left : right));
  return node->height;
}

int main(void) {

  struct avl_tree tree;
  avl_tree_initialize(&tree, compare_data, offsetof(struct user_data, node));

  struct user_data data[100];

  for (int i=0; i<100; i++) {
    data[i].key = (i * 37) % 100;
    avl_tree_insert(&tree, &data[i]);

    int previous = 0;
    int first = 1;
    check_tree(tree.root, &previous, &first);
  }

  for (int i=0; i<100; i++) {
    struct user_data key = {.key = i};
    struct user_data *found = avl_tree_find(&tree, &key);
    assert(found != NULL && found->key == i);
  }

  struct user_data missing = {.key = 100};
  assert(avl_tree_find(&tree, &missing) == NULL);

  struct user_data duplicate = {.key = 37};
  avl_tree_insert(&tree, &duplicate);
  assert(avl_tree_find(&tree, &duplicate) != &duplicate);

  printf("AVL tree: 100 values inserted and found\n");
  printf("Tree height: %d\n", tree.root->height);
  return 0;
}
