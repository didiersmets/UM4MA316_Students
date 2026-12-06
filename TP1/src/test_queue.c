#include <stdio.h>
#include <stdlib.h>
#include "circular_buffer_queue.h"

int main(int argc, char *argv[])
{
    if (argc != 2) {
        printf("Usage: %s n\n", argv[0]);
        return EXIT_FAILURE;
    }

    int n = atoi(argv[1]);

    if (n < 0) {
        return EXIT_FAILURE;
    }

    struct Queue *q = queue_init(sizeof(int), 1);

    if (q == NULL) {
        return EXIT_FAILURE;
    }

    size_t l_max = 0;

    for (int i = 0; i < n; i++) {

        int p = rand();

        if (p % 2 == 0) {
            queue_enqueue(q, &p);
        } else {
            if (!is_empty(q)) {
                int dummy;
                queue_dequeue(q, &dummy);
            }
        }

        if (l_max < queue_length(q)) {
            l_max = queue_length(q);
        }
    }

    printf("%d %zu\n", n, l_max);

    queue_dispose(q);

    return (int)l_max;
}
