#include <stdlib.h>
#include <stdio.h>
#include "TP2.h"

int initialize_mesh2D(struct Mesh2D* m, int vtx_capacity, int tri_capacity){
	
	m->nv = 0 ; 
	m-> vert = malloc(vtx_capacity*sizeof(struct Vertex));
	m->nt = 0;
	m->tri = malloc(tri_capacity*sizeof(struct Triangle));
	return 0;
}


void dispose_mesh2D(struct Mesh2D* m){
	free(m->vert);
	free(m-> tri);
}

double area_mesh2D(struct Mesh2D* m){
	double s = 0;
	for(int i = 0;i< m->nt; i++){
		double loc = 0;
		struct Vertex a = m->vert[m->tri[i].trig[0]], b = m->vert[m->tri[i].trig[1]] , c = m->vert[m->tri[i].trig[2]];
		loc = 0.5 * ( (b.x - a.x)*(c.y-a.y) - (b.y - a.y)*(c.x - a.x));
		s = s + loc;
	}
	return s;
}
