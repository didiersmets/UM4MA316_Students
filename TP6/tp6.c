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
  
  int n = T -> n;
  double *mat = T -> a;

  for(int p = 0; p < n - 1; p++) {
    if(mat[p * n + p] == 0) return -1;
    for(int i = p + 1; i < n; i++) {
      mat[i * n + p] = mat[i * n + p] / mat[p * n + p];
      for(int j = p + 1; j < n; j++) {
        mat[i * n + j] = mat[i * n + j] - mat[i * n + p] * mat[p * n + j];
      }
    }
  }

  if(mat[(n - 1) * n + n  -1] != 0) return 0;

  return -1;
}

/* Solves A x = b, where T contains the LU factorisation of A (Algorithm 2.3).
 * On input, x contains b; on output, x contains the solution. */
void lu_solve(const struct DenseMatrix *T, double *x)
{ 
  int n = T -> n;
  double* mat = T -> a;

  // L solve
  for(int j = 0; j < n; j++) {
    for(int k = 0; k < j; k++) {
      x[j] = x[j] - mat[j * n + k] * x[k];
    }
  }

  // U solve
  for(int p = n - 1; p >= 0; p--) {
    for(int k = p + 1; k < n; k++) {
      x[p] = x[p] - mat[p * n + k] * x[k];
    }
    x[p] = x[p] / mat[p * n + p];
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

  int n = T -> n;
  double *mat = T -> a;

  for(int i = 0; i < n; i++) perm[i] = i;

  for(int p = 0; p < n - 1; p++) {
    // pivoting
    int q = p;
    for(int i = p + 1; i < n; i++) {
      if(absval(mat[i * n + p]) > absval(mat[q * n + p])) q = i;
    }
    if(absval(mat[q * n + p]) < TOL) return -1;

    // swap rows p and q of T and perm[p], perm[q]
    for(int j = 0; j < n; j++) {
      double tmp = mat[p * n + j];
      mat[p * n + j] = mat[q * n + j];
      mat[q * n + j] = tmp;
    }
    int tmp = perm[p];
    perm[p] = perm[q];
    perm[q] = tmp;

    // gaussian elimination
    for(int i = p + 1; i < n; i++) {
      mat[i * n + p] = mat[i * n + p] / mat[p * n + p];
      for(int j = p + 1; j < n; j++) {
        mat[i * n + j] = mat[i * n + j] - mat[i * n + p] * mat[p * n + j];
      }
    }
  }

  if(absval(mat[(n - 1) * n + n - 1]) < TOL) return -1;

  return 0;
}

/* Solves A x = b, where T and perm contain the PLU factorisation of A. On input, x contains
 * b; on output, x contains the solution. Since PA = LU, we solve L U x = P b. */
void lu_pivot_solve(const struct DenseMatrix *T, const int *perm, double *x)
{
  int n = T -> n;

  double* Pb = malloc(n * sizeof(double));
  for(int i = 0; i < n; i++) {
    Pb[i] = x[perm[i]];
  }

  for(int i = 0; i < n; i++) x[i] = Pb[i];
  free(Pb);

  lu_solve(T, x);
}

/* ======================================================================================
 * Part 3 (Exercise 6). Fill-in.
 * ====================================================================================== */

/* Number of entries of T with |T(i,j)| > TOL. */
int count_nonzeros(const struct DenseMatrix *T)
{
  int n = T -> n;
  double* mat = T -> a;

  int count = 0;
  for(int i = 0; i < n; i++) {
    for(int j = 0; j < n; j++) {
      if(absval(mat[i * n + j]) > TOL) count++;
    }
  }
  
  return count;
}

/* Arrow matrix (A already allocated, all entries 0): n on the diagonal and 1 in the
 * first row and the first column if first = 1, in the last row and the last column if
 * first = 0. */
void arrow_matrix(struct DenseMatrix *A, int first)
{
  int n = A -> n;
  double* mat = A -> a;

  for(int i = 0; i < n; i++) mat[i * n + i] = n;

  if(first == 1) {
    for(int i = 1; i < n; i++) {
      mat[0 + i] = 1;
      mat[i * n] = 1;
    }
  }
  else {
    for(int i = 0; i < n - 1; i++) {
      mat[(n - 1) * n + i] = 1;
      mat[i * n + n - 1]   = 1;
    }
  }
}

/* ======================================================================================
 * main: add the lines given in each exercise of the sheet.
 * ====================================================================================== */

int main(void)
{

  printf("--------------\nexcercise 1:\n--------------\n");
  {
    double v[9] = {4, 2, 1, 2, 4, 2, 1, 2, 4};
    struct DenseMatrix A, T;
    dense_initialize(&A, 3); dense_set(&A, v); dense_copy(&T, &A);
    int ret = lu_decompose(&T);
    printf(" lu_decompose returns %d, T =\n", ret);
    dense_print(&T);

    dense_dispose(&A);
    dense_dispose(&T);
  }


  printf("--------------\nexcercise 2.2:\n--------------\n");
  {
    double v[9] = {4, 2, 1, 2, 4, 2, 1, 2, 4};
    struct DenseMatrix T;
    dense_initialize(&T, 3); dense_set(&T, v);
    lu_decompose(&T);

    double x[3] = {7, 8, 7};
    lu_solve(&T, x);
    print_vector("x", x, 3);

    dense_dispose(&T);
  }


  printf("--------------\nexcercise 2.3:\n--------------\n");
  {
    int n = 100;

    struct DenseMatrix A, T;
    double* b = malloc(n * sizeof(double));
    double* x = malloc(n * sizeof(double));

    dense_initialize(&A, n); random_dd_matrix(&A); dense_copy(&T, &A);
    for(int i = 0; i < n; i++) {
      b[i] = 1;
      x[i] = 1;
    }

    lu_decompose(&T);
    lu_solve(&T, x);

    printf("residual: %e\n", residual(&A, x, b));

    dense_dispose(&A);
    dense_dispose(&T);
    free(x);
    free(b);
  }

/*
  printf("------------\nexcercise 3:\n--------------\n");
  {
    printf(" %6s %14s %14s\n", "n", "factorise (s)", "solve (s)");
    for (int n = 100; n <= 1600; n *= 2) {
    struct DenseMatrix B;
    dense_initialize(&B, n); random_dd_matrix(&B);
    double *y = malloc(n * sizeof(double));
    double t0 = seconds();
    lu_decompose(&B);
    double t1 = seconds();
    for (int r = 0; r < 100; ++r) {
    // 100 solves: one is too fast to measure
    for (int i = 0; i < n; ++i) y[i] = 1.0;
    lu_solve(&B, y);
    }
    double t2 = seconds();
    printf(" %6d %14.4f %14.6f\n", n, t1 - t0, (t2 - t1) / 100);
    free(y); dense_dispose(&B);
    }
  }
*/

  printf("--------------\nexcercise 4:\n--------------\n");
  {
    struct DenseMatrix T;
    int ret = 0;

    double v1[4] = {0, 1, 1, 0};
    dense_initialize(&T, 2); dense_set(&T, v1);
    ret = lu_decompose(&T);
    printf(" [0 1; 1 0]: lu_decompose returns %d\n", ret);
    dense_dispose(&T);
    double eps = 1e-20, v2[4] = {eps, 1, 1, 1}, x2[2] = {1, 2};
    dense_initialize(&T, 2); dense_set(&T, v2);
    lu_decompose(&T); lu_solve(&T, x2);
    print_vector("[eps 1; 1 1], without pivoting: x", x2, 2);
    dense_dispose(&T);
  }


  printf("--------------\nexcercise 5:\n--------------\n");
  {
    struct DenseMatrix A, T;
    int ret = 0;

    double v3[9] = {1, 2, 3, 2, 4, 5, 3, 5, 6};
    int perm[3];
    dense_initialize(&A, 3); dense_set(&A, v3); dense_copy(&T, &A);
    ret = lu_decompose(&T);
    printf(" without pivoting: lu_decompose returns %d\n", ret);
    dense_dispose(&T); dense_copy(&T, &A);
    ret = lu_pivot(&T, perm);
    printf(" with pivoting: lu_pivot returns %d, perm = %d %d %d, T =\n", ret,
    perm[0], perm[1], perm[2]);
    dense_print(&T);
    double x3[3] = {6, 11, 14};
    lu_pivot_solve(&T, perm, x3);
    print_vector("x", x3, 3);
  }

  printf("--------------\nexcercise 5.4:\n--------------\n");
  {
    int n = 100;

    struct DenseMatrix A, T;
    double* b = malloc(n * sizeof(double));
    double* x = malloc(n * sizeof(double));

    dense_initialize(&A, n); random_matrix(&A); dense_copy(&T, &A);
    for(int i = 0; i < n; i++) {
      b[i] = 1;
      x[i] = 1;
    }

    lu_decompose(&T);
    lu_solve(&T, x);
    printf("LU without pivoting residual: %e\n", residual(&A, x, b));

    dense_copy(&T, &A);
    for(int i = 0; i < n; i++) x[i] = 1;
    int *perm = malloc(n * sizeof(int));
    lu_pivot(&T, perm);
    lu_pivot_solve(&T, perm, x);
    printf("LU with pivoting residual: %e\n", residual(&A, x, b));

    dense_dispose(&A);
    dense_dispose(&T);
    free(x);
    free(b);
  }

  printf("--------------\nexcercise 6:\n--------------\n");
  {
    struct DenseMatrix A;
    for (int first = 1; first >= 0; --first) {
    dense_initialize(&A, 8); arrow_matrix(&A, first); dense_print(&A);
    int before = count_nonzeros(&A);
    lu_decompose(&A);
    printf(" first = %d: %d nonzeros in A, %d in T\n", first, before,
    count_nonzeros(&A));
    dense_dispose(&A);
    }
  }

  return 0;
}
