#include "avl_tree_pcb.h"

#include <assert.h>
#include <stddef.h>

#define PCB_BALANCE_MASK ((uintptr_t)0x3)
#define PCB_SIDE_BIT ((uintptr_t)0x4)
#define PCB_PARENT_MASK (~(uintptr_t)0x7)

static inline void *node_to_data(const struct avl_tree *t, struct avl_node *n) {
  return (void *)((char *)n - t->offset);
}

static inline struct avl_node *data_to_node(const struct avl_tree *t,
                                            void *data) {
  return (struct avl_node *)((char *)data + t->offset);
}

static inline uintptr_t make_pcb(struct avl_node *parent, int side,
                                 int balance) {
  assert(((uintptr_t)parent & (uintptr_t)0x7) == 0);
  assert(side == 0 || side == 1);
  assert(balance >= -1 && balance <= 1);
  return (uintptr_t)parent | ((uintptr_t)side << 2) | (uintptr_t)(balance + 1);
}

static inline struct avl_node *get_parent(const struct avl_node *n) {
  return (struct avl_node *)(n->pcb & PCB_PARENT_MASK);
}

static inline int get_side(const struct avl_node *n) {
  return (int)((n->pcb & PCB_SIDE_BIT) >> 2);
}

static inline int get_balance(const struct avl_node *n) {
  return (int)(n->pcb & PCB_BALANCE_MASK) - 1;
}

static inline void set_balance(struct avl_node *n, int balance) {
  assert(balance >= -1 && balance <= 1);
  n->pcb = (n->pcb & ~PCB_BALANCE_MASK) | (uintptr_t)(balance + 1);
}

static inline void set_parent_and_side(struct avl_node *n,
                                       struct avl_node *parent, int side) {
  assert(((uintptr_t)parent & (uintptr_t)0x7) == 0);
  assert(side == 0 || side == 1);
  n->pcb =
      (uintptr_t)parent | ((uintptr_t)side << 2) | (n->pcb & PCB_BALANCE_MASK);
}

static inline void attach_to_parent(struct avl_tree *t, struct avl_node *parent,
                                    int side, struct avl_node *child) {
  if (parent) {
    parent->children[side] = child;
  } else {
    t->root = child;
  }
}

void avl_tree_initialize(struct avl_tree *t,
                         int (*cmp)(const void *, const void *), int offset) {
  assert(t != NULL && cmp != NULL && offset >= 0);
  t->root = NULL;
  t->cmp = cmp;
  t->offset = offset;
}

void *avl_tree_find(struct avl_tree *t, const void *data) {
  assert(t != NULL && data != NULL);
  struct avl_node *cur = t->root;

  while (cur) {
    void *cur_data = node_to_data(t, cur);
    int c = t->cmp(data, cur_data);
    if (c == 0)
      return cur_data;
    cur = cur->children[c > 0];
  }
  return NULL;
}

void avl_tree_insert(struct avl_tree *t, void *data) {
  assert(t != NULL && data != NULL);
  struct avl_node *n = data_to_node(t, data);
  assert(((uintptr_t)n & (uintptr_t)0x7) == 0);

  n->children[0] = NULL;
  n->children[1] = NULL;

  if (!t->root) {
    n->pcb = make_pcb(NULL, 0, 0);
    t->root = n;
    return;
  }

  struct avl_node *cur = t->root;
  struct avl_node *parent = NULL;
  int dir = 0;

  while (cur) {
    int c = t->cmp(data, node_to_data(t, cur));
    if (c == 0)
      return;
    parent = cur;
    dir = (c > 0);
    cur = cur->children[dir];
  }

  parent->children[dir] = n;
  n->pcb = make_pcb(parent, dir, 0);

  cur = n;
  while (parent) {
    dir = get_side(cur);
    int delta = 2 * dir - 1;
    int new_b = get_balance(parent) + delta;

    if (new_b == 0) {
      set_balance(parent, 0);
      break;
    }

    if (new_b == -1 || new_b == 1) {
      set_balance(parent, new_b);
      cur = parent;
      parent = get_parent(parent);
      continue;
    }
    struct avl_node *gp = get_parent(parent);
    int p_side = get_side(parent);
    int cb = get_balance(cur);

    if (cb == delta) {
      struct avl_node *sub = cur->children[!dir];
      parent->children[dir] = sub;
      if (sub)
        set_parent_and_side(sub, parent, dir);

      cur->children[!dir] = parent;
      parent->pcb = make_pcb(cur, !dir, 0);
      cur->pcb = make_pcb(gp, p_side, 0);
      attach_to_parent(t, gp, p_side, cur);
    } else {
      struct avl_node *w = cur->children[!dir];
      assert(w != NULL);
      int wb = get_balance(w);

      struct avl_node *t2 = w->children[!dir];
      struct avl_node *t3 = w->children[dir];

      parent->children[dir] = t2;
      if (t2)
        set_parent_and_side(t2, parent, dir);

      cur->children[!dir] = t3;
      if (t3)
        set_parent_and_side(t3, cur, !dir);

      w->children[!dir] = parent;
      w->children[dir] = cur;

      int b_parent = (wb == delta) ? -delta : 0;
      int b_cur = (wb == -delta) ? delta : 0;

      parent->pcb = make_pcb(w, !dir, b_parent);
      cur->pcb = make_pcb(w, dir, b_cur);
      w->pcb = make_pcb(gp, p_side, 0);
      attach_to_parent(t, gp, p_side, w);
    }
    break;
  }
}

void *avl_tree_first(struct avl_tree *t) {
  assert(t != NULL);
  struct avl_node *cur = t->root;
  if (!cur)
    return NULL;
  while (cur->children[0])
    cur = cur->children[0];
  return node_to_data(t, cur);
}

void *avl_tree_next(struct avl_tree *t, void *data) {
  assert(t != NULL && data != NULL);
  struct avl_node *cur = data_to_node(t, data);

  if (cur->children[1]) {
    cur = cur->children[1];
    while (cur->children[0])
      cur = cur->children[0];
    return node_to_data(t, cur);
  }

  struct avl_node *parent = get_parent(cur);
  while (parent && get_side(cur) == 1) {
    cur = parent;
    parent = get_parent(cur);
  }
  return parent ? node_to_data(t, parent) : NULL;
}
