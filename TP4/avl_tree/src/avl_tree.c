#include "../include/avl_tree.h"

#include <stddef.h>

static void *node_data(struct avl_tree *t, struct avl_node *node) {

  return (char *)node - t->offset;
}

static int height(struct avl_node *node) {

  return node == NULL ? 0 : node->height;
}

static void update_height(struct avl_node *node) {

  int left = height(node->left);
  int right = height(node->right);
  node->height = 1 + (left > right ? left : right);
}

static struct avl_node *rotate_right(struct avl_node *node) {

  struct avl_node *new_root = node->left;
  node->left = new_root->right;
  new_root->right = node;
  update_height(node);
  update_height(new_root);
  return new_root;
}

static struct avl_node *rotate_left(struct avl_node *node) {

  struct avl_node *new_root = node->right;
  node->right = new_root->left;
  new_root->left = node;
  update_height(node);
  update_height(new_root);
  return new_root;
}

static struct avl_node *insert_node(struct avl_tree *t, struct avl_node *root,
                                    struct avl_node *node, void *data) {

  if (root == NULL) {
    node->left = NULL;
    node->right = NULL;
    node->height = 1;
    return node;
  }

  int cmp = t->cmp(data, node_data(t, root));

  if (cmp < 0) {
    root->left = insert_node(t, root->left, node, data);
  }

  else if (cmp > 0) {
    root->right = insert_node(t, root->right, node, data);
  }

  else {
    return root;
  }

  update_height(root);
  int balance = height(root->left) - height(root->right);

  if (balance > 1) {
    if (height(root->left->left) < height(root->left->right)) {
      root->left = rotate_left(root->left);
    }
    return rotate_right(root);
  }

  if (balance < -1) {
    if (height(root->right->right) < height(root->right->left)) {
      root->right = rotate_right(root->right);
    }
    return rotate_left(root);
  }

  return root;
}

void avl_tree_initialize(struct avl_tree *t,
                         int (*cmp)(const void *, const void *), int offset) {

  t->root = NULL;
  t->cmp = cmp;
  t->offset = offset;
}

void *avl_tree_find(struct avl_tree *t, const void *data) {

  struct avl_node *node = t->root;

  while (node != NULL) {
    int cmp = t->cmp(data, node_data(t, node));

    if (cmp == 0) {
      return node_data(t, node);
    }
    node = cmp < 0 ? node->left : node->right;
  }

  return NULL;
}

void avl_tree_insert(struct avl_tree *t, void *data) {

  struct avl_node *node = (struct avl_node *)((char *)data + t->offset);
  t->root = insert_node(t, t->root, node, data);
}
