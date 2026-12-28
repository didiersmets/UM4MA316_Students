#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include <string.h>
#include "main.h"


int main(){

	int val[] = {10, 20, 50, 100,200,500,1000};
	int taille_val = sizeof(val)/sizeof(val[0]);

	double t_bubble[taille_val];
    double t_insert[taille_val];
	double t_merge[taille_val];	

	int rep = 1000;
	srand((unsigned int)time(NULL));

	for(int i = 0;i <  taille_val;i++){
		int *p = malloc(sizeof(int)*val[i]);
		int* p2 = malloc(sizeof(int)*val[i]);
		double t1 =  0;
		double t2 = 0;
		double t3 = 0;
		for (int j = 0; j < rep; j++){
			for(int k = 0;k< val[i];k++){
				p[k] = rand();
			}
			memcpy(p2, p, sizeof(int)*val[i]);
			clock_t deb = clock();
			bubble_sort(p2,val[i]);
			clock_t fin = clock();
			t1 += fin - deb;
		

			memcpy(p2, p, sizeof(int)*val[i]);
			deb = clock();
			insertion_sort(p2,val[i]);
			fin = clock();
			t2 += fin - deb;
			

			memcpy(p2, p, sizeof(int)*val[i]);
			deb = clock();
			merge_sort(p2,val[i]);
			fin = clock();
			t3 += fin - deb;
			
		
		}
		t_bubble[i] = (t1/rep) /CLOCKS_PER_SEC;
		t_insert[i] =( t2/rep) /CLOCKS_PER_SEC;
		t_merge[i] = (t3/rep) /CLOCKS_PER_SEC;


		free(p);
		free(p2);

	}
	
	FILE *f = fopen("temps.txt","w");
	fprintf(f,"N bubble insert merge\n");
	for (int i = 0; i < taille_val; i++){
		fprintf(f,"%d %.6e %.6e %.6e\n",val[i],t_bubble[i],
			t_insert[i],t_merge[i]);
	}
	fclose(f);

	int gnu = system(
        "gnuplot -e \""
        "set logscale xy; "
        "set xlabel 'N'; set ylabel 'Temps (s)'; "
		"set terminal pngcairo size 1000,600;"
		"set output 'temps.png';"
        "plot 'temps.txt' using 1:2 with linespoints title 'bubble', "
        "'temps.txt' using 1:3 with linespoints title 'insert', "
        "'temps.txt' using 1:4 with linespoints title 'merge';"
		"unset output\""
    );
    (void)gnu;

	return 0;
}
