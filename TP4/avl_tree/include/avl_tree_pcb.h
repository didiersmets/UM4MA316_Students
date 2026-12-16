#ifndef AVL_TREE_PCB_H
#define AVL_TREE_PCB_H

#include <stdint.h>

struct avl_pcb_node {
  struct avl_pcb_node *children[2];
  uintptr_t pcb;
};

struct avl_pcb_tree {
  struct avl_pcb_node *root;
  int (*cmp)(const void *, const void *);
  int offset;
};

void avl_pcb_tree_initialize(struct avl_pcb_tree *t,
                             int (*cmp)(const void *, const void *), int offset);

void *avl_pcb_tree_find(struct avl_pcb_tree *t, const void *data);

void avl_pcb_tree_insert(struct avl_pcb_tree *t, void *data);

void *avl_pcb_tree_first(struct avl_pcb_tree *t);

void *avl_pcb_tree_next(struct avl_pcb_tree *t, const void *data);

#endif
