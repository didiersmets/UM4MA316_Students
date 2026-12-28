#include <stdio.h>

void insertion_sort(int *A, int n){
	for(int i = 0; i<n-1; i++){
		int j = i;
		while (A[j+1] < A[j]){
                        int temp = A[j];
                       	A[j] = A[j+1];
                       	A[j+1] = temp;
                       	if (j > 0){
                               	j = j - 1;
                      	}
			else{break;}
               	}
	}
}
