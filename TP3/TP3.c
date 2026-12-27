



int edge_pos_in_tri(int v1, int v2, struct Triangle t){
	for (int i=0,i <3, i++){
		if ( v1 == t[i%3] && v2 == t[(i+1)%3]){
			return i;
		}
	}
	return -1;
}

int tris_are_neighbors(int tri1, int tri2, const struct Mesh* m){
	for (int i =0, i < 3, i++){
		int a,b = m->tri[tri1].trig[i%3], m->tri[tri1].trig[(i+1)%3];
		if (edge_pose_in_tri(b,a,m->tri[tri2] != -1){
			return i;
		}
		}
	}

	return -1;

}
int* build_adjacency_table1(const struct Mesh *m){
	int *adj = malloc(3*m->nt*sizeof(int));
	memset(adj,-1,3*m->nt*sizeof(int));

	for (int i = 0; i < nt, i++){
		

		for(int j =0; j < nt; j++){
			z = tris_are_neighbors(i,j,m);
			if( i != j && z!= -1){
				adj[3*i+z] = j;
			}
		}
	}
	
	return adj;	

}


struct HashTable *build_edge_table1(cont struct Mesh* m){
	struct Edge {
		int v1;
		int v2;
	}
	struct Edge ed;
	struct HashTable* hash = hash_table_init(3*m->nt,sizeof(Edge),sizeof(int));
	
	for (int i = 0; i < m->nt; i++){
		for (int j = 0; j < 3; j++){
			ed.v1 = m->tri[i].trig[j%3];
			ed.v2 = m->tri[i].trig[(j+1)%3];
			hash_table_insert(hash,&ed,&i);
		}
	}
	


	return hash;

}


int* build_adjacency_table2(const struct Mesh *m){
	int* adj = malloc(3*m->nt*sizeof(int));
	struct HashTable* hash = build_edge_table1(m);
	struct Edge ed;
	for (int i = 0; i < m->nt; i++){
		for (int j = 0; j<3;j++){
			ed.v2 = m->tri[i].trig[j%3];
			ed.v1 = m->tri[i].trig[(j+1)%3];
			void* a = hash_table_find(hash,&ed);
			if (a == NULL){
				adj[3*i+j] = -1;
			}	
			else {
				adj[3*i+j] = *(int *)a;
			}
		}
	}
	hash_table_fini(hash);
	free(hash);
	return adj;
}
		



struct EdgeTable{
	int *head;
	int *next;
};

void edge_table_initialize(struct EdgeTable *et, int nvert, int ntri){

	struct EdgeTable* table = malloc(sizeof(struct EdgeTable));
	table->head = malloc(nvert*sizeof(int));
	memset(table->head,-1,nvert*sizeof(int));
	table->next = malloc(3*ntri*sizeof(int));
	memset(table->next,-1,3*ntri*sizeof(int));
}

void edge_table_dispose(struct EdgeTable *et){
	free(et->head);
	free(et->next);
	et->head = NULL;
	et->next = NULL;
}

void edge_table_insert(int v1,int edge_code, struct EdgeTable *et){
	int tmp = et->head[v1];
	et->head[v1] = edge_code;
	et->next[edge_code] = tmp;
	
}

int edge_table_find(int v1, int v2, const struct EdgeTable *et, const struct Mesh *m){
	int e = et->head[v1];
	while (e != -1){
		int tria = e/3;
		int pos = e%3;
		if (m->tri[tria].trig[(pos+1)%3] == v2){
			return tri;
		}
		e = et->next[e];
			
	}
	return -1;
}

struct EdgeTable* build_edge_table3(const struct Mesh* m){
	struct EdgeTable* et = malloc(sizeof(struct EdgeTable));
	edge_table_initialize(et, m->nv, m->nt);
	for (int i = 0; i< m->nt; i++){
		for (int j=0; j<3; j++){
			edge_table_insert(m->tri[i].trig[j],(3*i+j)%3,et);
		}
	}


	return et;

}


int* build_adjacency_table3(const struct Mesh* m){
	int* adj = malloc(3*m->nt*sizeof(int));
	memset(adj,-1,3*m->nt*sizeof(int));
	struct EdgeTable* et = build_edge_table3(m);
	for (int i = 0; i < m->nt; i++){
		for (int j = 0; j < m-> 3; j++){
			int n = edge_table_find(m->tri[i].trig[(j+1)%3],m->tri[i].trig[j%3],et,m);
			adj[3*i+j] = n;
		}

	}
	free(et);
	return adj;
}

