#include <stdio.h>
#include "../include/mesh2D.h"
#include "readmesh.c"
int main(void) {
    struct Mesh2D m;
    if (initialize_mesh2D(&m, 4, 2) != 0){
        printf("Erreur : mempire insuffisante\n");
        return 1;
    }
    m.nv =4;
    m.vert[0].x = 0.0;  m.vert[0].y = 0.0;
    m.vert[1].x = 1.0;  m.vert[1].y = 0.0;
    m.vert[2].x = 1.0;  m.vert[2].y = 1.0;
    m.vert[3].x = 0.0;  m.vert[3].y = 1.0;
    m.nt = 2;
    m.tri[0].idx[0] = 0;  m.tri[0].idx[1] = 1;  m.tri[0].idx[2] = 2;
    m.tri[1].idx[0] = 0;  m.tri[1].idx[1] = 2;  m.tri[1].idx[2] = 3;
    printf("Aire du carre : %f (attendu : 1.000000)\n", area_mesh2D(&m));
    // sens inverse,
    m.tri[0].idx[1] = 2;  m.tri[0].idx[2] = 1;
    m.tri[1].idx[1] = 3;  m.tri[1].idx[2] = 2;
    //test
    printf("Aire inversee : %f (attendu : -1.000000)\n", area_mesh2D(&m));
    dispose_mesh2D(&m);

    struct Mesh2D lu;
    if(read_mesh2D(&lu, "../mesh2-tp2.mesh") != 0){
        printf("Erreur : lecture du fichier impossible\n");
            return 1;
        }
    printf("Aire lue : %f \n", area_mesh2D(&lu));
    if(mesh2D_to_gnuplot(&lu, "mesh2.dat") != 0){
        printf("Erreur : ecriture du fichier impossible\n");
        }
    if (write_mesh2D(&lu, "copie.mesh") != 0){
        printf("Erreur : ecriture du fichier format mesh impossible\n");
        }
    dispose_mesh2D(&lu);
    // on relit la copie pour trouver le meme aire
    if(read_mesh2D(&lu, "../mesh2-tp2.mesh") != 0){
        printf("Erreur : lecture du fichier impossible\n");
            return 1;
        }
    printf("Aire copie : %f \n", area_mesh2D(&lu));
    dispose_mesh2D(&lu);
    return 0;
}