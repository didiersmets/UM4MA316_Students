#include <stdio.h>
#include <stdlib.h>

void bubble_sort(int *adr,int nbr){
	for(int i = 0; i< nbr-1; i++){
		for(int j = 0; j < nbr-1-i; j++){
			if ( *(adr+j) > *(adr+j+1)){
				int temp = *(adr+j);
				*(adr+j) = *(adr+j+1);
				*(adr+j+1) = temp;
			}	
		}
	}

}

