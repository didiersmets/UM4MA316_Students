#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void Merge(int* T, int p, int q, int r,int* D){
	int idxA = 0;
	int idxB = 1;
	int sA = q - p + 1;
	int sB = r - q;
	int* C = malloc(sizeof(int)*(r-p+1));

	for(int idxC = 0; idxC < sA + sB ;idxC++){

		if ((idxB > sB+1)|| ((idxA < sA) && (T[p+idxA] <= T[q+idxB] ))){
			C[idxC] = T[p+idxA++];
		}

		else{
			C[idxC] = T[q+idxB++];
		}
	}
	
        memcpy(D+p,C,sizeof(int)*(r-p+1));	

	free(C);
}


void merge_sort_recursive(int* C, int p, int r, int* D){
	if (p<r){
                int q = (p+r)/2;
                merge_sort_recursive(D,p,q,C);
                merge_sort_recursive(D,q+1,r,C);
                Merge(C,p,q,r,D);
        }		

}

void merge_sort(int *A, int N){
	int* B = malloc(sizeof(int)*N);
	memcpy(B,A,sizeof(int)*N);
	merge_sort_recursive(B,0,N-1,A);
	free(B);
}
