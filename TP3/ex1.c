#include "hash_tables.h"
#include "mesh_adjacency.h"
#include <stdlib.h>
#include <string.h>
int edge_pos_in_tri (int v1, int v2, struct Triangle t) {
	for (int j = 0; j<3; j++){
		if(t.idx[j] == v1 && t.idx[(j+1)%3]==v2){
			return j;
		}
	}
	return -1;
}

int tris_are_neighbors (int tri1, int tri2, const struct Mesh *m){
	struct Triangle t1 = m->triangles[tri1];
	struct Triangle t2 = m->triangles[tri2];
	for(int i = 0; i<3; i++){
		int pos = edge_pos_in_tri(t2.idx[(i+1)%3], t2.idx[i], t1);
		if (pos!=-1) return pos;
	}
	return -1;
}

int *build_adjacency_table1(const struct Mesh *m){
	int* adj = malloc(3*m->ntri * sizeof(int));
	for(int i = 0; i < 3*m->ntri; i++){
		adj[i] = -1;
	}

	for(int i = 0; i < m->ntri; i++){
		for(int j = 0; j < m->ntri; j++){
			if (i == j) continue;

			int edge = tris_are_neighbors(i, j, m);
			if (edge != -1) adj[3*i+edge] = j;
		}
	}
	return adj;
}


struct HashTable *build_edge_table1(const struct Mesh *m){
	struct HashTable *ht = hash_table_init(6*(size_t)m->ntri+1, sizeof(struct Edge), sizeof(int));
	if (!ht) return NULL;
	for (int i=0; i<m->ntri; i++){
		struct Triangle t = m->triangles[i];
		for (int j=0; j<3; j++){
			struct Edge e;
			memset(&e, 0, sizeof e);
			e.v1 = t.idx[j];
			e.v2 = t.idx[(j+1)%3];
			hash_table_insert(ht, &e, &i);
		}
	}

	return ht;
}


int *build_adjacency_table2(const struct Mesh *m){
	int *adj = malloc(3*m->ntri*sizeof(int));
	if (!adj) return NULL;
	for (int i=0; i<3*m->ntri; i++){
		adj[i] = -1;
	}

	struct HashTable *ht = build_edge_table1(m); 
	if (!ht) {
		free(adj);
		return NULL;
	}

	for (int i=0; i<m->ntri; i++){
		struct Triangle t = m->triangles[i];
		for (int j=0; j<3; j++){
			struct Edge e;
			memset(&e, 0, sizeof e);
			e.v1 = t.idx[(j+1)%3];
			e.v2 = t.idx[j];
			void *res = hash_table_find(ht,&e);
			if (res){
				int neighbor;
				memcpy(&neighbor, res, sizeof neighbor);
				adj[3*i+j] = neighbor;
			}
		}
	}

	hash_table_fini(ht);
	return adj;
}



void edge_table_initialize(struct EdgeTable *et, int nvert, int ntri){
	et->head = malloc((size_t)nvert*sizeof *et->head);
	et->next = malloc(3*(size_t)ntri*sizeof *et->next);

	if(!et->head||!et->next){
		free(et->head);
		free(et->next);

		et->head = NULL;
		et->next = NULL;

		return;
	}

	for (int i = 0; i<nvert; i++){
		et->head[i] = -1;
	}

	for (int i = 0; i<3*ntri; i++){
		et->next[i] = -1;
	}
}

void edge_table_dispose(struct EdgeTable *et){
	free(et->head);
	free(et->next);

	et->head = NULL;
	et->next = NULL;
}

void edge_table_insert(int v1, int edge_code, struct EdgeTable *et){
	et->next[edge_code]=et->head[v1];
	et->head[v1]=edge_code;
}

int edge_table_find(int v1, int v2, const struct EdgeTable *et, const struct Mesh *m){
	for(int code = et->head[v1]; code!=-1; code=et->next[code]){
		int i = code/3;
		int j = code%3;

		if(m->triangles[i].idx[(j+1)%3]==v2) return code;
	}
	return -1;
}

struct EdgeTable *build_edge_table3(const struct Mesh *m){
	struct EdgeTable *et = malloc(sizeof *et);

	if(!et) return NULL;

	edge_table_initialize(et, m->nvert, m->ntri);

	if(!et->head||!et->next){
		free(et);
		return NULL;
	}

	for(int i = 0; i<m->ntri; i++){
		for(int j = 0; j<3; j++){
			edge_table_insert(m->triangles[i].idx[j], 3*i+j, et);
		}
	}
	return et;
}

int *build_adjacency_table3(const struct Mesh *m){
	int *adj = malloc(3*m->ntri*sizeof(int));
        if (!adj) return NULL;
        for (int i=0; i<3*m->ntri; i++){
                adj[i] = -1;
        }

	struct EdgeTable *et = build_edge_table3(m);

	if(!et){
		free(adj);
		return NULL;
	}

	for(int i = 0; i<m->ntri; i++){
		struct Triangle t = m->triangles[i];
		for (int j = 0; j<3; j++){
			int code = edge_table_find(t.idx[(j+1)%3], t.idx[j], et, m);

			if (code!=-1){
				adj[3*i+j] = code/3;
			}
		}
	}
	edge_table_dispose(et);
	free(et);
	return adj;
}







		












































