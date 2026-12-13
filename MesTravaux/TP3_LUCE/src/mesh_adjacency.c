#include "../include/mesh_adjacency.h"
#include <stdio.h>
#include <stdlib.h>

int edge_pos_in_tri(int v1, int v2, struct Triangle t){


    // v1/v2/v3 sont des indices d'un tableau de vertex

    if ((t.v1 == v1) && ( t.v2 == v2)){ 
        return 0;
        } else if ((t.v2 == v1) && ( t.v3 == v2)){
            return 1;
        } else if ((t.v3 == v1) && ( t.v1 == v2)) {
            return 2;
        }  else {
        return -1;
    }
    return 0;
}

int tris_are_neighbors(int tri1, int tri2, const struct Mesh *m){
    //On suppose que deux points de vertices ne possèdent pas les mêmes coordonnées
    //On suppose que deux points d'un même triangle ne sont pas identiques



    if (tri1<0 || tri2<0 || tri1>=m->ntri || tri2>=m->ntri){
        fprintf(stdout,"erreur : indices trop grands par rapport au nombre de triangles\n");
        return -1;
    }
    int i = 0;
    int j = 0;
    int save_indice_vertices_tri1[2];
    int save_indice_vertices_tri2[2];
    save_indice_vertices_tri1[0]=-1;
    save_indice_vertices_tri1[1]=-1;

    while(i<3){
        while(j<3){
            if(m->triangles[tri1].idx[i]==m->triangles[tri2].idx[j]){
                //ils partagent un même point
                if (save_indice_vertices_tri1[0]==-1){
                    //un point commun entre les deux tri a-t-il déjà été trouvé ? 
                    save_indice_vertices_tri1[0]=i;
                    save_indice_vertices_tri2[0]=j;
                } else {
                    save_indice_vertices_tri1[1]=i;
                    save_indice_vertices_tri2[1]=j;
                }
                break;
            }
            j++;
        }
        i++;
        j=0;
    }
    if (save_indice_vertices_tri1[1]==-1){
        return -1;
    }

    /*
    //ci dessous se trouve un test vérifier si les points des triangles correspondent bien
    //à ceux formant une arête commune

    fprintf(stdout,"save_indice_vertices_tri1[0] = %d\n",save_indice_vertices_tri1[0]);
    fprintf(stdout,"save_indice_vertices_tri1[1] = %d\n",save_indice_vertices_tri1[1]);
    fprintf(stdout,"save_indice_vertices_tri2[0] = %d\n",save_indice_vertices_tri2[0]);
    fprintf(stdout,"save_indice_vertices_tri2[1] = %d\n",save_indice_vertices_tri2[1]);
    */


    //calcul de l'orientation

    //on nomme deux sens :
    // si 1, alors v1->v2
    // si 2, alors v2->v1

    int sens_tri1 = (edge_pos_in_tri(m->triangles[tri1].idx[save_indice_vertices_tri1[0]],
    m->triangles[tri1].idx[save_indice_vertices_tri1[1]], m->triangles[tri1]) != -1) ? 1 : 2 ;

    int sens_tri2 = (edge_pos_in_tri(m->triangles[tri2].idx[save_indice_vertices_tri2[0]],
    m->triangles[tri2].idx[save_indice_vertices_tri2[1]], m->triangles[tri2]) != -1) ? 1 : 2;

    //printf("sens1 = %d sens2 = %d\n",sens_tri1, sens_tri2);



    if (sens_tri1 == sens_tri2){
        //même sens, donc pas voisins
        return -1;
    } else { //rend le common edge du premier triangle
        if (sens_tri1 == 1){
            return edge_pos_in_tri(m->triangles[tri1].idx[save_indice_vertices_tri1[0]],
    m->triangles[tri1].idx[save_indice_vertices_tri1[1]], m->triangles[tri1]);
        } else {
            return edge_pos_in_tri(m->triangles[tri1].idx[save_indice_vertices_tri1[1]],
    m->triangles[tri1].idx[save_indice_vertices_tri1[0]], m->triangles[tri1]);
        }
    }
}


int *build_adjacency_table1(const struct Mesh *m){
    int taille_adj = m->ntri * 3;
    int* adj = malloc(taille_adj*sizeof(int));

    for(int i = 0; i<taille_adj; i++){
        adj[i]=-1;
    }

    int i = 0;
    int voisinOuNon = -1;


    while(i<m->ntri){
        for(int j=i+1; j<m->ntri;j++){
            
            voisinOuNon = tris_are_neighbors(i,j, m);
            if(voisinOuNon !=-1){
              
                 if(adj[i*3+voisinOuNon]!=-1){
                    printf("\nREWRITE I\n");
                    printf("adj[%d] = %d, will be replaced by %d\n",i*3+voisinOuNon,adj[i*3+voisinOuNon],j);
                    printf("Probleme : le triangle tri[%d] est voisin avec tri[%d] sur le cote %d mais deja voisin avec tri[%d] \n",i, j , voisinOuNon, adj[i*3+voisinOuNon] );

                } else {
                    if (adj[j*3+tris_are_neighbors(j,i, m)]!= -1 ){
                        printf("\nREWRITE J\n");
                        printf("adj[%d] = %d, will be replaced by %d\n",j*3+tris_are_neighbors(j,i, m),adj[j*3+tris_are_neighbors(j,i, m)],i);
                        printf("Probleme : le triangle tri[%d] est voisin avec tri[%d] sur le cote %d mais deja voisin avec tri[%d] \n",j, i , tris_are_neighbors(j,i, m), adj[j*3+tris_are_neighbors(j,i, m)] );


                    }
                } //permet de voir si deux triangles partagent le même voisin pour la même arête
                
                adj[i*3+voisinOuNon] = j;
                adj[j*3+tris_are_neighbors(j,i, m)]=i; //puisqu'être voisin est une propriété symétrique
            }
        }
        i++;
    }

    /*for(int i=0; i<taille_adj; i++){
        if (adj[i]!=-1){
        printf("adj[%d] = %d\n",i, adj[i]);}
    } //pour vérifier
    */

    return adj;
}

struct HashTable *build_edge_table1(const struct Mesh *m){
    struct HashTable *ht = hash_table_init((9*m->ntri)/2+1, sizeof(struct Edge), sizeof(int));
    struct Edge arete;
    for(int i=0; i<m->ntri; i++){
        for(int j = 0; j<3; j++){
            arete.v1 = m->triangles[i].idx[j];
            arete.v2 = m->triangles[i].idx[(j+1)%3];
            hash_table_insert(ht, &arete, &i);
        }
    }
    return ht;
}

int *build_adjacency_table2(const struct Mesh *m){
    int taille_adj = m->ntri * 3;
    int* adj = malloc(taille_adj*sizeof(int));
    struct HashTable *ht = build_edge_table1(m);
    struct Edge arete;
    int *valeur; //triangle associé à une arete

    for(int i=0; i<m->ntri; i++){
        for(int j=0; j<3;j++){
            arete.v1 = m->triangles[i].idx[(j+1)%3];
            arete.v2 = m->triangles[i].idx[j];
            valeur = hash_table_find(ht, &arete);
            if (valeur !=NULL){
                adj[3*i+j] = *valeur;
            } else {
                adj[3*i+j] = -1;
            }
        }
    }
    hash_table_fini(ht);
    free(ht);
    return adj;
}

void edge_table_initialize(struct EdgeTable *et, int nvert, int ntri){

    int *head = malloc(sizeof(int)*nvert);
    int *next = malloc(sizeof(int)*ntri*3);
    for(int i=0; i<nvert ; i++){
        head[i]=-1;
    }
    for(int i=0; i<ntri*3 ; i++){
        next[i]=-1;
    }
    et->head = head;
    et->next = next;
}

void edge_table_dispose(struct EdgeTable *et){
    free(et->head);
    free(et->next);
}

void edge_table_insert(int v1, int edge_code, struct EdgeTable *et){
    int save;
    if (et->head[v1]==-1){
        et->head[v1]=edge_code;
    } else {
        save = et->head[v1];
        et->head[v1] = edge_code;
        et->next[edge_code] = save;
    }
}

int edge_table_find(int v1, int v2, const struct EdgeTable *et, const struct Mesh *m){
    int adj_indice = et->head[v1];
    int t_index = adj_indice/3;
    int arete_index = adj_indice%3;
    

    while (adj_indice!=-1){
        if (m->triangles[t_index].idx[(arete_index+1)%3]!=v2){
            adj_indice = et->next[adj_indice];
            t_index = adj_indice/3;
            arete_index = adj_indice%3;
        } else {
            return adj_indice;
        }
    }
    return -1;
}

struct EdgeTable *build_edge_table3(const struct Mesh *m){
    struct EdgeTable *et = malloc(sizeof(struct EdgeTable));
    edge_table_initialize(et, m->nvert, m->ntri);

    for(int i=0; i<m->ntri; i++){
        for(int j=0; j<3;j++){
            edge_table_insert(m->triangles[i].idx[j],i*3+j, et );
        }
    }
    return et;
}


int *build_adjacency_table3(const struct Mesh *m){
    int *adj = malloc(3*m->ntri*sizeof(int));
    struct EdgeTable *et = build_edge_table3(m);
    int adj_indice;

    for(int i = 0; i<m->ntri;i++){
        for(int j = 0; j<3; j++){
            adj_indice = edge_table_find(m->triangles[i].idx[(j+1)%3],(m->triangles[i].idx[j]),et , m);
            if (adj_indice ==-1){
                adj[i*3+j] = -1;
            } else {
                adj[i*3+j] = adj_indice/3;
            }
        }
    }

    edge_table_dispose(et);
    free(et);
    return adj;
}