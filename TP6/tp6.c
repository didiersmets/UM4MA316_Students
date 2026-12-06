/*
 * TP 6 -- LU factorisation and pivoting.
 *
 * Compile:  gcc -Wall tp6.c -o tp6
 * Run:      ./tp6
 *
 * Part 0 is provided: dense matrices, printing, test matrices, timing.
 * Parts 1 to 3 correspond to the exercises of the sheet: complete the functions marked TODO.
 * In main(), at the end of the file, add the lines given in each exercise of the sheet.
 */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

/* ======================================================================================
 * Part 0 (provided). Dense matrices.
 * ====================================================================================== */

#define TOL 1e-12 /* in lu_pivot and count_nonzeros, |x| < TOL is considered to be zero */

/* An n x n matrix, stored row after row: entry (i,j) is a[i*n + j], for 0 <= i,j < n. */
struct DenseMatrix {
  int n;
  double *a;
};

double absval(double x) { return x < 0 ? -x : x; }

/* Allocates an n x n matrix filled with zeros. */
int dense_initialize(struct DenseMatrix *A, int n)
{
  A->n = n;
  A->a = calloc((size_t)n * n, sizeof(double));
  return A->a ? 0 : -1;
}

void dense_dispose(struct DenseMatrix *A) { free(A->a); }

/* Allocates B and copies A into it. */
int dense_copy(struct DenseMatrix *B, const struct DenseMatrix *A)
{
  if (dense_initialize(B, A->n)) return -1;
  for (int k = 0; k < A->n * A->n; ++k) B->a[k] = A->a[k];
  return 0;
}

/* Fills A (already allocated) with the n*n values of the array v, row after row. */
void dense_set(struct DenseMatrix *A, const double *v)
{
  for (int k = 0; k < A->n * A->n; ++k) A->a[k] = v[k];
}

void dense_print(const struct DenseMatrix *A)
{
  for (int i = 0; i < A->n; ++i) {
    printf("   ");
    for (int j = 0; j < A->n; ++j) printf(" %8.4g", A->a[i * A->n + j]);
    printf("\n");
  }
}

void print_vector(const char *name, const double *x, int n)
{
  printf("  %s =", name);
  for (int i = 0; i < n; ++i) printf(" %.6g", x[i]);
  printf("\n");
}

/* max_i |(Ax - b)_i| */
double residual(const struct DenseMatrix *A, const double *x, const double *b)
{
  int n = A->n;
  double r = 0.0;
  for (int i = 0; i < n; ++i) {
    double s = -b[i];
    for (int j = 0; j < n; ++j) s += A->a[i * n + j] * x[j];
    if (absval(s) > r) r = absval(s);
  }
  return r;
}

/* Random matrix with entries in [-1, 1]. */
void random_matrix(struct DenseMatrix *A)
{
  for (int k = 0; k < A->n * A->n; ++k) A->a[k] = 2.0 * rand() / RAND_MAX - 1.0;
}

/* Random matrix with entries in [-1, 1], plus n+1 on the diagonal: it is strictly diagonally
 * dominant, hence it admits an LU factorisation (Proposition 2.4). */
void random_dd_matrix(struct DenseMatrix *A)
{
  int n = A->n;
  random_matrix(A);
  for (int i = 0; i < n; ++i) A->a[i * n + i] += n + 1;
}

/* Elapsed processor time in seconds, to measure computing times:
 *   double t0 = seconds();  ... work ...;  double t = seconds() - t0;                    */
double seconds(void) { return (double)clock() / CLOCKS_PER_SEC; }

/* ======================================================================================
 * Part 1 (Exercises 1 and 2). LU factorisation without pivoting.
 * ====================================================================================== */

/* In-place LU factorisation, Algorithm 2.2 of the lecture notes. On output, T contains
 * L below the diagonal (the diagonal of L, made of ones, is not stored) and U on and above
 * the diagonal. Returns 0 on success, and -1 if a pivot T(p,p) = 0 is met. */
int lu_decompose(struct DenseMatrix *T)
{
    int n = T->n;

    for (int p = 0; p < n - 1; p++) {

        if (T->a[p * n + p] == 0.0)
            return -1;

        for (int i = p + 1; i < n; i++) {

            T->a[i * n + p] /= T->a[p * n + p];

            for (int j = p + 1; j < n; j++) {

                T->a[i * n + j] -=
                    T->a[i * n + p] * T->a[p * n + j];
            }
        }
    }

    if (T->a[(n - 1) * n + (n - 1)] == 0.0)
        return -1;

    return 0;
}

/* Solves A x = b, where T contains the LU factorisation of A (Algorithm 2.3).
 * On input, x contains b; on output, x contains the solution. */
void lu_solve(const struct DenseMatrix *T, double *x)
{
    int n = T->n;

    

    for (int i = 0; i < n; i++) {

        for (int j = 0; j < i; j++) {

            x[i] -= T->a[i * n + j] * x[j];
        }
    }

    

    for (int i = n - 1; i >= 0; i--) {

        for (int j = i + 1; j < n; j++) {

            x[i] -= T->a[i * n + j] * x[j];
        }

        x[i] /= T->a[i * n + i];
    }
}

/* ======================================================================================
 * Part 2 (Exercise 5). LU factorisation with partial pivoting.
 * ====================================================================================== */

/* In-place PLU factorisation with partial pivoting, Algorithm 2.4 of the lecture notes.
 * perm (an array of n integers) describes P: on output, row i of PA is row perm[i] of A.
 * Returns 0 on success, and -1 if A is singular (all candidate pivots < TOL). */
int lu_pivot(struct DenseMatrix *T, int *perm)
{
    int n = T->n;

    for (int i = 0; i < n; i++) {
        perm[i] = i;
    }

    for (int p = 0; p < n; p++) {

        

        int q = p;

        for (int i = p + 1; i < n; i++) {

            if (absval(T->a[i * n + p]) >
                absval(T->a[q * n + p])) {

                q = i;
            }
        }

        

        if (absval(T->a[q * n + p]) < TOL)
            return -1;

        

        if (q != p) {

            for (int j = 0; j < n; j++) {

                double tmp = T->a[p * n + j];

                T->a[p * n + j] = T->a[q * n + j];

                T->a[q * n + j] = tmp;
            }

            int tmp = perm[p];

            perm[p] = perm[q];

            perm[q] = tmp;
        }

        

        for (int i = p + 1; i < n; i++) {

            T->a[i * n + p] /= T->a[p * n + p];

            for (int j = p + 1; j < n; j++) {

                T->a[i * n + j] -=
                    T->a[i * n + p] * T->a[p * n + j];
            }
        }
    }

    return 0;
}

/* Solves A x = b, where T and perm contain the PLU factorisation of A. On input, x contains
 * b; on output, x contains the solution. Since PA = LU, we solve L U x = P b. */
void lu_pivot_solve(const struct DenseMatrix *T,
                    const int *perm, double *x)
{
    int n = T->n;

    double *tmp = malloc(n * sizeof(double));

    if (tmp == NULL)
        return;

    for (int i = 0; i < n; i++) {
        tmp[i] = x[perm[i]];
    }

    for (int i = 0; i < n; i++) {
        x[i] = tmp[i];
    }

    free(tmp);

    lu_solve(T, x);
}

/* ======================================================================================
 * Part 3 (Exercise 6). Fill-in.
 * ====================================================================================== */

/* Number of entries of T with |T(i,j)| > TOL. */
int count_nonzeros(const struct DenseMatrix *T)
{
    int n = T->n;
    int count = 0;

    for (int i = 0; i < n; i++) {

        for (int j = 0; j < n; j++) {

            if (absval(T->a[i * n + j]) > TOL) {
                count++;
            }
        }
    }

    return count;
}

/* Arrow matrix (A already allocated, all entries 0): n on the diagonal and 1 in the
 * first row and the first column if first = 1, in the last row and the last column if
 * first = 0. */
void arrow_matrix(struct DenseMatrix *A, int first)
{
    int n = A->n;

    for (int i = 0; i < n; i++) {
        A->a[i * n + i] = n;
    }

    if (first == 1) {

        for (int i = 1; i < n; i++) {

            A->a[i] = 1.0;
            A->a[i * n] = 1.0;
        }
    }

    else {

        for (int i = 0; i < n - 1; i++) {

            A->a[(n - 1) * n + i] = 1.0;
            A->a[i * n + n - 1] = 1.0;
        }
    }
}

/* ======================================================================================
 * main: add the lines given in each exercise of the sheet.
 * ====================================================================================== */

int main(void)
{
    

    printf("\n===== Exercise 1 =====\n");

    double v[9] = {4, 2, 1,
                   2, 4, 2,
                   1, 2, 4};

    struct DenseMatrix A, T;

    dense_initialize(&A, 3);
    dense_set(&A, v);
    dense_copy(&T, &A);

    int ret = lu_decompose(&T);

    printf("lu_decompose returns %d, T =\n", ret);

    dense_print(&T);


    

    printf("\n===== Exercise 2 =====\n");

    double x[3] = {7, 8, 7};

    lu_solve(&T, x);

    print_vector("x", x, 3);

    dense_dispose(&A);
    dense_dispose(&T);


    

    dense_initialize(&A, 100);

    random_dd_matrix(&A);

    dense_copy(&T, &A);

    double b[100];
    double sol[100];

    for (int i = 0; i < 100; i++) {
        b[i] = 1.0;
        sol[i] = 1.0;
    }

    lu_decompose(&T);
    lu_solve(&T, sol);

    printf("Residual = %e\n", residual(&A, sol, b));

    dense_dispose(&A);
    dense_dispose(&T);


    

    printf("\n===== Exercise 3 =====\n");

    printf("%6s %14s %14s\n",
           "n", "factorise (s)", "solve (s)");

    for (int n = 100; n <= 1600; n *= 2) {

        struct DenseMatrix B;

        dense_initialize(&B, n);
        random_dd_matrix(&B);

        double *y = malloc(n * sizeof(double));

        double t0 = seconds();

        lu_decompose(&B);

        double t1 = seconds();

        for (int r = 0; r < 100; r++) {

            for (int i = 0; i < n; i++) {
                y[i] = 1.0;
            }

            lu_solve(&B, y);
        }

        double t2 = seconds();

        printf("%6d %14.4f %14.6f\n",
               n, t1 - t0, (t2 - t1) / 100);

        free(y);
        dense_dispose(&B);
    }


    

    printf("\n===== Exercise 4 =====\n");

    double v1[4] = {0, 1, 1, 0};

    dense_initialize(&T, 2);
    dense_set(&T, v1);

    ret = lu_decompose(&T);

    printf("[0 1; 1 0]: lu_decompose returns %d\n",
           ret);

    dense_dispose(&T);


    double eps = 1e-20;
    double v2[4] = {eps, 1, 1, 1};
    double x2[2] = {1, 2};

    dense_initialize(&T, 2);
    dense_set(&T, v2);

    lu_decompose(&T);
    lu_solve(&T, x2);

    print_vector("[eps 1; 1 1], without pivoting: x",
                 x2, 2);

    dense_dispose(&T);


    

    printf("\n===== Exercise 5 =====\n");

    double v3[9] = {1, 2, 3,
                    2, 4, 5,
                    3, 5, 6};

    int perm[3];

    dense_initialize(&A, 3);
    dense_set(&A, v3);
    dense_copy(&T, &A);

    ret = lu_decompose(&T);

    printf("without pivoting: lu_decompose returns %d\n",
           ret);

    dense_dispose(&T);

    dense_copy(&T, &A);

    ret = lu_pivot(&T, perm);

    printf("with pivoting: lu_pivot returns %d, "
           "perm = %d %d %d, T =\n",
           ret, perm[0], perm[1], perm[2]);

    dense_print(&T);

    double x3[3] = {6, 11, 14};

    lu_pivot_solve(&T, perm, x3);

    print_vector("x", x3, 3);

    dense_dispose(&A);
    dense_dispose(&T);


    

    dense_initialize(&T, 2);
    dense_set(&T, v2);

    double x4[2] = {1, 2};

    lu_pivot(&T, perm);
    lu_pivot_solve(&T, perm, x4);

    print_vector("[eps 1; 1 1], with pivoting: x",
                 x4, 2);

    dense_dispose(&T);


    

    dense_initialize(&A, 100);

    random_matrix(&A);

    dense_copy(&T, &A);

    for (int i = 0; i < 100; i++) {
        sol[i] = b[i];
    }

    ret = lu_decompose(&T);

    if (ret == 0) {

        lu_solve(&T, sol);

        printf("Residual without pivoting = %e\n",
               residual(&A, sol, b));
    }
    else {
        printf("LU without pivoting failed\n");
    }

    dense_dispose(&T);


    dense_copy(&T, &A);

    int permutation[100];

    for (int i = 0; i < 100; i++) {
        sol[i] = b[i];
    }

    ret = lu_pivot(&T, permutation);

    if (ret == 0) {

        lu_pivot_solve(&T, permutation, sol);

        printf("Residual with pivoting = %e\n",
               residual(&A, sol, b));
    }
    else {
        printf("LU with pivoting failed\n");
    }

    dense_dispose(&T);
    dense_dispose(&A);


    

    printf("\n===== Exercise 6 =====\n");

    for (int first = 1; first >= 0; first--) {

        dense_initialize(&A, 8);

        arrow_matrix(&A, first);

        dense_print(&A);

        int before = count_nonzeros(&A);

        lu_decompose(&A);

        printf("first = %d: %d nonzeros in A, %d in T\n",
               first, before, count_nonzeros(&A));

        dense_dispose(&A);
    }

    return 0;
}
