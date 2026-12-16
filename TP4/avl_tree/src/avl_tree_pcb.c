#include "../include/avl_tree_pcb.h"

#include <stddef.h>

static struct avl_pcb_node *parent(struct avl_pcb_node *node) {

  return (struct avl_pcb_node *)(node->pcb & ~(uintptr_t)7);
}

static int side(struct avl_pcb_node *node) {

  return (int)((node->pcb >> 2) & 1);
}

static int balance(struct avl_pcb_node *node) {

  return (int)(node->pcb & 3) - 1;
}

static void set_parent(struct avl_pcb_node *node, struct avl_pcb_node *p, int s) {

  node->pcb = (uintptr_t)p | ((uintptr_t)s << 2) | (node->pcb & 3);
}

static void set_balance(struct avl_pcb_node *node, int b) {

  node->pcb = (node->pcb & ~(uintptr_t)3) | (uintptr_t)(b + 1);
}

static void *node_data(struct avl_pcb_tree *t, struct avl_pcb_node *node) {

  return (char *)node - t->offset;
}

static void rotate(struct avl_pcb_tree *t, struct avl_pcb_node *node, int s) {

  struct avl_pcb_node *child = node->children[s];
  struct avl_pcb_node *middle = child->children[1-s];
  struct avl_pcb_node *p = parent(node);
  int old_side = side(node);

  if (p == NULL) {
    t->root = child;
  }
  else {
    p->children[old_side] = child;
  }
  set_parent(child, p, p == NULL ? 0 : old_side);

  node->children[s] = middle;
  if (middle != NULL) {
    set_parent(middle, node, s);
  }

  child->children[1-s] = node;
  set_parent(node, child, 1-s);
}

void avl_pcb_tree_initialize(struct avl_pcb_tree *t,
                             int (*cmp)(const void *, const void *), int offset) {

  t->root = NULL;
  t->cmp = cmp;
  t->offset = offset;
}

void *avl_pcb_tree_find(struct avl_pcb_tree *t, const void *data) {

  struct avl_pcb_node *node = t->root;

  while (node != NULL) {

    int c = t->cmp(data, node_data(t, node));
    if (c == 0) {
      return node_data(t, node);
    }
    node = node->children[c > 0];
  }

  return NULL;
}

void avl_pcb_tree_insert(struct avl_pcb_tree *t, void *data) {

  struct avl_pcb_node *node = t->root;
  struct avl_pcb_node *p = NULL;
  int s = 0;

  while (node != NULL) {

    int c = t->cmp(data, node_data(t, node));
    if (c == 0) {
      return;
    }
    p = node;
    s = c > 0;
    node = node->children[s];
  }

  node = (struct avl_pcb_node *)((char *)data + t->offset);
  node->children[0] = NULL;
  node->children[1] = NULL;
  node->pcb = (uintptr_t)p | ((uintptr_t)s << 2) | 1;

  if (p == NULL) {
    t->root = node;
    return;
  }
  p->children[s] = node;

  while (p != NULL) {

    int b = balance(p) + (s == 0 ? -1 : 1);
    if (b == 0) {
      set_balance(p, 0);
      break;
    }
    if (b == -1 || b == 1) {
      set_balance(p, b);
      s = side(p);
      p = parent(p);
      continue;
    }

    int heavy = b > 0;
    struct avl_pcb_node *child = p->children[heavy];
    if (balance(child) == (heavy ? 1 : -1)) {
      rotate(t, p, heavy);
      set_balance(p, 0);
      set_balance(child, 0);
    }
    else {
      struct avl_pcb_node *middle = child->children[1-heavy];
      int middle_balance = balance(middle);
      rotate(t, child, 1-heavy);
      rotate(t, p, heavy);
      if (heavy) {
        set_balance(p, middle_balance == 1 ? -1 : 0);
        set_balance(child, middle_balance == -1 ? 1 : 0);
      }
      else {
        set_balance(p, middle_balance == -1 ? 1 : 0);
        set_balance(child, middle_balance == 1 ? -1 : 0);
      }
      set_balance(middle, 0);
    }
    break;
  }
}

void *avl_pcb_tree_first(struct avl_pcb_tree *t) {

  struct avl_pcb_node *node = t->root;
  if (node == NULL) {
    return NULL;
  }
  while (node->children[0] != NULL) {
    node = node->children[0];
  }
  return node_data(t, node);
}

void *avl_pcb_tree_next(struct avl_pcb_tree *t, const void *data) {

  struct avl_pcb_node *node = (struct avl_pcb_node *)((char *)data + t->offset);
  if (node->children[1] != NULL) {
    node = node->children[1];
    while (node->children[0] != NULL) {
      node = node->children[0];
    }
    return node_data(t, node);
  }

  while (parent(node) != NULL && side(node) == 1) {
    node = parent(node);
  }
  node = parent(node);
  return node == NULL ? NULL : node_data(t, node);
}
