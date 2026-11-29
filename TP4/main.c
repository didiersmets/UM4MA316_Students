#include <stdio.h>
#include <stdlib.h>
#include "priority_queue.h"


int main(void) {
    struct priority_queue q;

    int max_id = 7;
    if (priority_queue_init(&q, max_id) != 0) {
	fprintf(stderr, "Erreur d'initialisation\n");
	return 1;
    }

    int   ids[8]  = {0, 1, 2, 3, 4, 5, 6, 7};
    float vals[8] = {3, 9.0f, 1.2f, 7, 3.14f, 0.9f, 5, 6};

    for (int i = 0; i < 8; i++) {
	priority_queue_push(&q, ids[i], vals[i]);
	printf("push : id = %d, val = %.2f\n", ids[i], vals[i]);
    }
    puts("");

    for (int i = 0; i < 8; i++) {
	printf("position = %d, id = %d\n", i, q.heap[i].id);
    }
    puts("");

    for (int i = 0; i < 8; i++) {
	struct priority_data d = priority_queue_pop(&q);
	printf("pop  : id = %d, val = %.2f\n", d.id, d.val);
    }
    puts("");

    return 0;
}
