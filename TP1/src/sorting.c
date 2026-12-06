#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
void bubble_sort(int *T, int N){
	for(int i=N-1; i>0; --i){
		for(int j=0; j<i; ++j){
			if(T[j]>T[j+1]){
				int tmp=T[j];
				T[j]=T[j+1];
				T[j+1]=tmp;
			}
		}
	}
}

void insertion_sort(int *T, int N)
{
    for (int i = 1; i < N; ++i) {

        int j = i;

        while (j > 0 && T[j] < T[j - 1]) {

            int tmp = T[j];
            T[j] = T[j - 1];
            T[j - 1] = tmp;

            --j;
        }
    }
}

void merge(int *T, int p, int q, int r)
{
    int *S = malloc((r - p + 1) * sizeof(int));

    if (S == NULL) {
        exit(EXIT_FAILURE);
    }

    int k = 0;
    int i = p;
    int j = q + 1;

    while (i <= q && j <= r) {

        if (T[i] <= T[j]) {

            S[k] = T[i];
            ++i;
            ++k;

        } else {

            S[k] = T[j];
            ++j;
            ++k;
        }
    }

    while (i <= q) {
        S[k++] = T[i++];
    }

    while (j <= r) {
        S[k++] = T[j++];
    }

    for (int i = 0; i < k; ++i) {
        T[p + i] = S[i];
    }

    free(S);
}

void mergesort(int *T, int p, int r)
{
    if (p < r) {

        int q = p + (r - p) / 2;

        mergesort(T, p, q);

        mergesort(T, q + 1, r);

        merge(T, p, q, r);
    }
}

void merge_sort(int *T, int N){
	mergesort(T, 0, N-1);
}

double measure_time(void (*sort)(int *, int),
                    const int *T, int N)
{
    int *A = malloc(N * sizeof(int));

    if (A == NULL) {
        exit(EXIT_FAILURE);
    }

    int repeats = 100;
    double elapsed;

    do {

        clock_t start = clock();

        for (int k = 0; k < repeats; ++k) {

            memcpy(A, T, N * sizeof(int));

            sort(A, N);
        }

        elapsed = (double)(clock() - start)
                  / CLOCKS_PER_SEC;

        if (elapsed >= 0.05) {
            break;
        }

        repeats *= 2;

    } while (1);

    free(A);

    return elapsed / repeats;
}

int main(void)
{
    int size[] = {10, 20, 50, 100, 200, 500, 1000};

    int s = sizeof(size) / sizeof(int);

    FILE *fb = fopen("bubble_sorting.dat", "w");
    FILE *fi = fopen("insertion_sorting.dat", "w");
    FILE *fm = fopen("merge_sorting.dat", "w");

    if (fb == NULL || fi == NULL || fm == NULL) {

        if (fb != NULL) fclose(fb);
        if (fi != NULL) fclose(fi);
        if (fm != NULL) fclose(fm);

        return EXIT_FAILURE;
    }

    printf("N\tBubble\t\tInsertion\tMerge\n");

    for (int i = 0; i < s; ++i) {

        int N = size[i];

        int *T = malloc(N * sizeof(int));

        if (T == NULL) {
            fclose(fb);
            fclose(fi);
            fclose(fm);
            return EXIT_FAILURE;
        }

        for (int j = 0; j < N; ++j) {
            T[j] = rand();
        }

        double tb = measure_time(bubble_sort, T, N);
        double ti = measure_time(insertion_sort, T, N);
        double tm = measure_time(merge_sort, T, N);

        fprintf(fb, "%d %.10f\n", N, tb);
        fprintf(fi, "%d %.10f\n", N, ti);
        fprintf(fm, "%d %.10f\n", N, tm);

        printf("%d\t%.8f\t%.8f\t%.8f\n",
               N, tb, ti, tm);

        free(T);
    }

    fclose(fb);
    fclose(fi);
    fclose(fm);

    system("gnuplot src/sorting.gp");

    return 0;
}



