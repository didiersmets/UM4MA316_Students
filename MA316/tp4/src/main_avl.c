#include "avl_tree.h"

#include <assert.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct word_entry {
  const char *word;
  struct avl_node node;
  int value;
};

static int cmp_word_entry(const void *a, const void *b) {
  const struct word_entry *wa = (const struct word_entry *)a;
  const struct word_entry *wb = (const struct word_entry *)b;
  return strcmp(wa->word, wb->word);
}

static int check_avl(const struct avl_tree *t, const struct avl_node *n,
                     const struct word_entry **prev) {
  if (!n)
    return 0;

  int hl = check_avl(t, n->left, prev);

  const struct word_entry *cur =
      (const struct word_entry *)((const char *)n - t->offset);
  if (*prev != NULL) {
    assert(strcmp((*prev)->word, cur->word) < 0);
  }
  *prev = cur;

  int hr = check_avl(t, n->right, prev);

  int diff = hr - hl;
  assert(diff >= -1 && diff <= 1);
  int expected_h = 1 + (hl > hr ? hl : hr);
  assert(n->height == expected_h);
  return expected_h;
}

struct int_entry {
  int key;
  struct avl_node node;
};

static int cmp_int(const void *a, const void *b) {
  int ka = ((const struct int_entry *)a)->key;
  int kb = ((const struct int_entry *)b)->key;
  return (ka > kb) - (ka < kb);
}

static int check_avl_int(const struct avl_tree *t, const struct avl_node *n,
                         int *has_prev, int *prev_key) {
  if (!n)
    return 0;
  int hl = check_avl_int(t, n->left, has_prev, prev_key);
  const struct int_entry *cur =
      (const struct int_entry *)((const char *)n - t->offset);
  if (*has_prev)
    assert(*prev_key < cur->key);
  *has_prev = 1;
  *prev_key = cur->key;
  int hr = check_avl_int(t, n->right, has_prev, prev_key);
  assert(hr - hl >= -1 && hr - hl <= 1);
  int eh = 1 + (hl > hr ? hl : hr);
  assert(n->height == eh);
  return eh;
}

int main(void) {
  struct avl_tree tree;
  avl_tree_initialize(&tree, cmp_word_entry,
                      (int)offsetof(struct word_entry, node));

  const char *words[] = {"delta", "alpha",   "charlie", "echo",  "bravo",
                         "golf",  "foxtrot", "hotel",   "india", "juliet"};
  int n_words = (int)(sizeof(words) / sizeof(words[0]));

  struct word_entry *entries = malloc((size_t)n_words * sizeof(*entries));
  assert(entries != NULL);

  for (int i = 0; i < n_words; i++) {
    entries[i].word = words[i];
    entries[i].value = i * 10;
    avl_tree_insert(&tree, &entries[i]);
  }

  const struct word_entry *prev = NULL;
  int h = check_avl(&tree, tree.root, &prev);
  printf("AVL chaines valide (hauteur = %d pour %d mots).\n", h, n_words);

  struct word_entry query = {.word = "foxtrot"};
  struct word_entry *found = avl_tree_find(&tree, &query);
  assert(found != NULL && strcmp(found->word, "foxtrot") == 0 &&
         found->value == 60);
  printf("Trouve : %s (value=%d)\n", found->word, found->value);

  struct word_entry missing = {.word = "zulu"};
  assert(avl_tree_find(&tree, &missing) == NULL);

  free(entries);

  const int N = 20000;
  struct int_entry *arr = malloc((size_t)N * sizeof(*arr));
  assert(arr != NULL);

  for (int mode = 0; mode < 3; mode++) {
    struct avl_tree itree;
    avl_tree_initialize(&itree, cmp_int, (int)offsetof(struct int_entry, node));
    srand(123);
    for (int i = 0; i < N; i++) {
      if (mode == 0)
        arr[i].key = i;
      else if (mode == 1)
        arr[i].key = N - 1 - i;
      else
        arr[i].key = (i * 2654435761u) & 0x7FFFFFFF;
      avl_tree_insert(&itree, &arr[i]);
    }
    int has_prev = 0, prev_key = 0;
    int ih = check_avl_int(&itree, itree.root, &has_prev, &prev_key);
    for (int i = 0; i < N; i++) {
      struct int_entry q = {.key = arr[i].key};
      struct int_entry *res = avl_tree_find(&itree, &q);
      assert(res != NULL && res->key == arr[i].key);
    }
    printf("Stress test mode %d OK (N=%d, hauteur=%d)\n", mode, N, ih);
  }

  free(arr);
  printf("Tous les tests de avl_tree ont reussi\n");
  return 0;
}
