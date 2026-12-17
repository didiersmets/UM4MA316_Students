#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include "mesh_adjacency.h"
#include "mesh_io.h"

int main(int argc, char **argv){
    if(argc != 2){
        printf("Usage: %s filename\n", argv[0]);
        return 1;
    }

    struct Mesh m;
    initialize_mesh(&m);

    if(read_mesh_from_wavefront_file(&m, argv[1]) != 0){
        printf("Cannot read mesh\n");
        return 1;
    }

    printf("Vertices: %d\n", m.nvert);
    printf("Triangles: %d\n", m.ntri);

    clock_t start, end;

    int *adj1 = NULL;

    if(m.ntri < 10000){
        start = clock();
        adj1 = build_adjacency_table1(&m);
        end = clock();

        printf("Method 1: %f s\n",
               (double)(end-start)/CLOCKS_PER_SEC);
    }
    else{
        printf("Method 1: skipped\n");
    }

    start = clock();
    int *adj2 = build_adjacency_table2(&m);
    end = clock();

    printf("Method 2: %f s\n",
           (double)(end-start)/CLOCKS_PER_SEC);

    start = clock();
    int *adj3 = build_adjacency_table3(&m);
    end = clock();

    printf("Method 3: %f s\n",
           (double)(end-start)/CLOCKS_PER_SEC);

    if(adj1 && adj2){
        printf("Method 1 == Method 2: %d\n",
               memcmp(adj1, adj2, 3*m.ntri*sizeof(int)) == 0);
    }

    if(adj2 && adj3){
        printf("Method 2 == Method 3: %d\n",
               memcmp(adj2, adj3, 3*m.ntri*sizeof(int)) == 0);
    }

    free(adj1);
    free(adj2);
    free(adj3);

    dispose_mesh(&m);

    return 0;
}