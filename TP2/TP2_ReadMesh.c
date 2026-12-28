#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "TP2.h"

int read_mesh2D(struct Mesh2D* m, const char* file){
	FILE* f = fopen(file,"r");
	if (f == NULL) {
		return -1;
	}
	char kw[64];
	char ligne[100];
	int dim,vtx, triangles;
	while (fscanf(f,"%63s",kw) == 1 && strcmp(kw,"End")!=0 ){
		if (strcmp(kw, "Vertices") == 0){
			fscanf(f,"%d",&vtx);
		}
		else if (strcmp(kw,"Triangles") == 0){
			fscanf(f,"%d",&triangles);
		}
	}

	initialize_mesh2D(m,vtx,triangles);
	m->nv = vtx;
	m->nt = triangles;
	rewind(f);

	while (fscanf(f,"%63s",kw) == 1 && strcmp(kw,"End")!=0){
		if (strcmp(kw,"Vertices")==0){
			int g;
			double h;
			fscanf(f, "%d", &g);
			for (int i = 0; i < vtx; i++){
				fscanf(f,"%lf %lf %lf %d",&m->vert[i].x,&m->vert[i].y,&h,&g);
		}
		}

		else if (strcmp(kw,"Triangles")==0){
			int g;
			double h;
			fscanf(f, "%d", &g);
			for (int i =0; i < triangles; i++){
				fscanf(f,"%d %d %d %d",&m->tri[i].trig[0], &m->tri[i].trig[1], &m->tri[i].trig[2],&g);
				m->tri[i].trig[0] -= 1;
                		m->tri[i].trig[1] -= 1;
                		m->tri[i].trig[2] -= 1;
			
			
			}
		}
	       

	}



	fclose(f);
	return 0;
		

}

int mesh2D_to_gnuplot(struct Mesh2D* m, const char* file){
	
	FILE* f = fopen(file,"w");

	for (int i = 0; i < m->nt; i++){
		struct Vertex a = m->vert[m->tri[i].trig[0]] , b = m->vert[m->tri[i].trig[1]], c = m->vert[m->tri[i].trig[2]];
		fprintf(f, "%lf %lf\n", a.x, a.y);
		fprintf(f, "%lf %lf\n", b.x, b.y);
	       	fprintf(f, "%lf %lf\n", c.x, c.y);
                fprintf(f, "%lf %lf\n\n", a.x, a.y);
	}
	fclose(f);

	return 0;
}


int write_mesh2D(struct Mesh2D* m, const char* file){
	FILE* f = fopen(file, "w");
	fprintf(f, "MeshVersionFormatted : 2\n");
	fprintf(f,"Dimension : 2\n");
	fprintf(f,"Vertices : %d\n", m->nv);
	for (int i = 0; i < m->nv; i++){
		fprintf(f,"%lf %lf\n", m->vert[i].x, m->vert[i].y);
	}
	fprintf(f,"Triangles : %d\n",m->nt);
	for (int i = 0; i < m->nt; i++){
		fprintf(f,"%d %d %d\n",m->tri[i].trig[0] +1, m->tri[i].trig[1]+1, m->tri[i].trig[2]+1);
	

	}
	fprintf(f,"End");
	fclose(f);
	return 0;
}
