#include<stdio.h>
#include<stdlib.h>
#include"TP3/include"


int edge_pos_in_tri(int v1, int v2, struct Triangle T){
    for (int i = 0 ; i<3; i++){
        int somm_act = T.idx[i];
        if(somm_act==v1){
            if(T.idx[(i+1)%3]==v2){
                return i;
            }
        }
    }
    return -1;
}


/*Exercice 2*/

int tris_are_neighbors(int tri1, int tri2, const struct Mesh*m){
    struct Triangle t1 = m->triangles[tri1];
    struct Triangle t2 = m->triangles[tri2];
    for (int i = 0; i<3; i++){
        int S = edge_pos_in_tri(t2.idx[i], t2.idx[(i+1)%3], t1);
        int P = edge_pos_in_tri(t2.idx[(i+1)%3], t2.idx[i], t1);
        if ((S=-1)&&(P=-1)){
            return -1;
        }else if (S!=-1){
            return S;
    
        }else if (P!=-1){
            return P;
        }
    }
}


/*Exercice 3*/

int * build_adjacency_table1(const struct Mesh* m){
    int N = m->ntri;
    int adj_table[3*N];
    struct triangle * T = m->triangles;
    for (int i = 0; i<N;i++){
        for (int j = 0; j<3; j++){
            adj[3*i+j] = -1;
        }
    }
    for (int i = 0; i<N ; i++){
        for (int k=0; k<N; k++){
            if (tris_are_neighbors(T[i], T[k], m)!= -1){
                int p = tris_are_neighbors(T[i], T[k], m);
                adj[3*i+p] = k;
            }
        }
    }
    return adj_table;
}tris

/*Pour la suite, on définit la structure Edge comme suit:*/

struct Edge{
    int v1; 
    int v2;
}



/*Exercice 4*/

struct Hashtable * build_edge_table1(cons struct Mesh*m){
    int capacity = 3*(m->ntri);
    struct Hashtable * ht = hash_table_init(capacity, sizeof(struct Edge), sizeof(int));
    for (int i=0;i<m->nvert;i++){
        for (int j=0; j< m->nvert; j++){
            int k=0;
            while((k<m->ntri)&&(edge_pos_in_tri(i,j,m->triangles[k])=-1)){
                k++;
            } /*A la sortie de cette boucle, on est certain de trouver un triangle qui contient l'arête (i,j)*/

            struct Edge * e = malloc(sizeof(struct Edge));
            e->v1 = i;
            e->v2 = j;

            hash_table_insert(ht,e,&k)
        }
    }
    return ht;
}



/*Exercice 5*/

int * build_adjacency_table2(const struct Mesh* m){
    int N = m->ntri;
    int adj_table[3*N];
    struct triangle * T = m->triangles;
    for (int i = 0; i<N;i++){
        for (int j = 0; j<3; j++){
            adj[3*i+j] = -1;
        }
    }

    struct Hashtable * ht = build_edge_table1(m);
    for (int k = 0; k<N; k++){
        for (int i 0; i<3; i++){
            struct Edge* e  = malloc(sizeof(struct Edge));
            e->v1 = T[k].idx[(i+1)%3];
            e->v2 = T[k].idx[i];
            if hash_table_find(ht,e){
                int p = *(hash_table_find(ht,e));
                adj_table[3*k + i] = p;
            }
        }
    }
    return adj_table;
}


/*Exercice 6*/



void edge_table_initialize(struct EdgeTable * et, int nvert, int ntri){
    int* V = malloc(nvert* sizeof(int));
    for (int i=0; i<nvert; i++){
        V[i]=-1;
    }
    int* E = malloc(3*ntri*sizeof(int));
    /*E est la liste des arêtes de notre table d'arêtes*/
    et->head = V;
    et->next = E;
}

void edge_table_dispose(struct EdgeTable * et){
    free(et->head);
    free(et->next);
    free(et);
}

void edge_table_insert(int v1, int edge_code, struct EdgeTable * et){
    if (et->head[v1]=-1){
        et->head[v1] = edge_code;
    }else{
        int tmp = et->head[v1];
        et->head[v1] = edge_code;
        et->next[edge_code] = tmp;
    }

}

int edge_table_find(int v1, int v2, const struct EdgeTable * et, const struct Mesh*m){
    if (et->head[v1] = -1){
        printf("-----Not find------");
        return -1;
    }
    
    int k=0;


    while((k<m->ntri)&&(edge_pos_in_tri(v1,v2,m->triangles[k])==-1)){
        k++;
    }
    if (k>=m->ntri){  /*On a pas trouvé le triangle qui contient l'arête (v1,v2)*/
        return -1;
    }else{ /*On a trouve le triangle k qui contient cette arête, donc on regarde la position de cette arête avec la fonction de l'exo 1*/
        int position_arete  = edge_pos_in_tri(v1,v2,m->triangle[k]);
        if (head[v1] == position_arete && next[head[v1]] = position_arete){
            return position_arete; 
        }


    }
}