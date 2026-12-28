#include <stdio.h>
#include "TP2.h"

int main(void) {
    struct Mesh2D m = {0};
    read_mesh2D(&m, "mesh2-tp2.mesh");

    printf("nv = %d, nt = %d\n", m.nv, m.nt);
    printf("Aire = %lf\n", area_mesh2D(&m));

    write_mesh2D(&m, "maille.mesh");
    dispose_mesh2D(&m);
    
    return 0;
}
