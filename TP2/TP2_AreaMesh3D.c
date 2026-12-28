#include <stdlib.h>
#include <stdio.h>

struct Vertex3D{
    double x, y, z;
};

struct Triangle3D{
    int trig[3];
};

struct Mesh3D {
    int nv;
    struct Vertex3D* vert;
    int nt;
    struct Triangle3D* tri;
};

int initialize_mesh3D(struct Mesh3D* m, int vtx_capacity, int tri_capacity){
	
	m->nv = 0 ; 
	m-> vert = malloc(vtx_capacity*sizeof(struct Vertex3D));
	m->nt = 0;
	m->tri = malloc(tri_capacity*sizeof(struct Triangle3D));
	return 0;
}


void dispose_mesh3D(struct Mesh3D* m){
	free(m->vert);
	free(m-> tri);
}

double volume_mesh3D(const struct Mesh3D* m) {
    double vol = 0.0;
    for (int i = 0; i < m->nt; i++) {
        struct Vertex3D a = m->vert[m->tri[i].trig[0]];
        struct Vertex3D b = m->vert[m->tri[i].trig[1]];
        struct Vertex3D c = m->vert[m->tri[i].trig[2]];

        double ux = b.x-a.x, uy = b.y-a.y, uz = b.z-a.z;
        double vx = c.x-a.x, vy = c.y-a.y, vz = c.z-a.z;

        double nx = uy*vz - uz*vy;
        double ny = uz*vx - ux*vz;
        double nz = ux*vy - uy*vx;

        double sx = a.x+b.x+c.x;
        double sy = a.y+b.y+c.y;
        double sz = a.z+b.z+c.z;

        vol += sx*nx + sy*ny + sz*nz;
    }
    return vol / 6.0;
}

int main(){
    return 0;
}
