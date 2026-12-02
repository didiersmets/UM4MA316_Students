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
              // Update the remaining coefficients
              T->a[i * n + j] -=
              T->a[i * n + p] * T->a[p * n + j];
          }
      }
  }

  // Check the last pivot
  if (T->a[(n - 1) * n + (n - 1)] == 0.0)
      return -1;

  return 0;
  /* TODO: translate Algorithm 2.2 into three nested loops (entry (i,j) is T->a[i*n + j]):
   *   for p = 0, ..., n-2:
   *     if T(p,p) == 0, return -1             (zero pivot: no LU without pivoting)
   *     for each row i > p:
   *       T(i,p) = T(i,p) / T(p,p)            (multiplier, stored in place of the zero)
   *       for each column j > p:
   *         T(i,j) = T(i,j) - T(i,p) * T(p,j)
   * Then check the last pivot T(n-1,n-1) in the same way, and return 0.                */
  return -1;
}

/* Solves A x = b, where T contains the LU factorisation of A (Algorithm 2.3).
 * On input, x contains b; on output, x contains the solution. */
void lu_solve(const struct DenseMatrix *T, double *x)
{
  int n = T->n;
  // 1) forward substitution with L (ones on the diagonal),
  for(int j = 0; j < n; j++){
    for(int k = 0; k< j; k++){
      x[j] -= T->a[j * n + k] * x[k];
    }
  }
  
  //2) backward substitution with U.  
  for(int p = 0; p < n; p++){
    int j = n - p - 1;
    for(int k = j + 1; k < n; k++){
      x[j] -= T->a[j * n + k] * x[k];
    }

    x[j] = x[j] / T->a[j * n + j];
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
  /* TODO: start with perm[i] = i. For each p: find the row q >= p with the largest
   * |T(q,p)|; if it is < TOL, return -1; swap rows p and q of T (all columns) and
   * perm[p], perm[q]; then eliminate below the pivot as in lu_decompose.               */
  int n = T->n;

  for (int i = 0; i < n; i++)
    perm[i] = i;

  for (int p = 0; p < n; p++) {

    // Pivot: row q >= p with the largest |T(q,p)|
    int q = p;
    for (int i = p + 1; i < n; i++)
      if (absval(T->a[i * n + p]) > absval(T->a[q * n + p]))
        q = i;

    if (absval(T->a[q * n + p]) < TOL)
      return -1;

    // Swap rows p and q of T, and perm[p], perm[q]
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

    // Elimination below the pivot, as in lu_decompose
    for (int i = p + 1; i < n; i++) {
      T->a[i * n + p] /= T->a[p * n + p];
      for (int j = p + 1; j < n; j++)
        T->a[i * n + j] -= T->a[i * n + p] * T->a[p * n + j];
    }
  }

  return 0;
}

/* Solves A x = b, where T and perm contain the PLU factorisation of A. On input, x contains
 * b; on output, x contains the solution. Since PA = LU, we solve L U x = P b. */
void lu_pivot_solve(const struct DenseMatrix *T, const int *perm, double *x)
{
  /* TODO: 1) compute P b in an auxiliary array (malloc), entry i being b[perm[i]],
   *       2) copy it into x and free the auxiliary array, 3) call lu_solve.             */
  int n = T->n;

  double *pb = malloc(n * sizeof(double));
  if (pb == NULL)
    return;

  for (int i = 0; i < n; i++)
    pb[i] = x[perm[i]];

  for (int i = 0; i < n; i++)
    x[i] = pb[i];

  free(pb);

  lu_solve(T, x);
}

/* ======================================================================================
 * Part 3 (Exercise 6). Fill-in.
 * ====================================================================================== */

/* Number of entries of T with |T(i,j)| > TOL. */
int count_nonzeros(const struct DenseMatrix *T)
{
  /* TODO */
  int nnz = 0;

  for (int k = 0; k < T->n * T->n; k++)
    if (absval(T->a[k]) > TOL)
      nnz++;

  return nnz;
}

/* Arrow matrix (A already allocated, all entries 0): n on the diagonal and 1 in the
 * first row and the first column if first = 1, in the last row and the last column if
 * first = 0. */
void arrow_matrix(struct DenseMatrix *A, int first)
{
  /* TODO */
  int n = A->n;
  int k = first ? 0 : n - 1; // row and column of the arrow

  for (int i = 0; i < n; i++) {
    A->a[k * n + i] = 1;
    A->a[i * n + k] = 1;
  }

  for (int i = 0; i < n; i++)
    A->a[i * n + i] = n;
}

/* ======================================================================================
 * main: add the lines given in each exercise of the sheet.
 * ====================================================================================== */

int main(void)
{
  /* Exercise 1 */
  double v[9] = {4, 2, 1, 2, 4, 2, 1, 2, 4};

  struct DenseMatrix A, T;

  dense_initialize(&A, 3);
  dense_set(&A, v);
  dense_copy(&T, &A);

  int ret = lu_decompose(&T);

  printf("lu_decompose returns %d, T =\n", ret);
  dense_print(&T);

  /* Exercise 2 */
  double x[3] = {7, 8, 7};
  lu_solve(&T, x);
  print_vector("x", x, 3);
  dense_dispose(&A);
  dense_dispose(&T);

  struct DenseMatrix B, TB;
  dense_initialize(&B, 100);
  random_dd_matrix(&B);
  dense_copy(&TB,&B);

  double b[100], x100[100];
  for(int i=0; i < 100; i++){
    b[i] = 1.0;
    x100[i] = 1.0;
  }

  int ret2 = lu_decompose(&TB);
  if(ret2==0){
    lu_solve(&TB, x100);

    double resid = residual(&B, x100, b);

    printf("Residual: %e\n",resid);
  }else
    printf("LU factorisation failed\n");

  dense_dispose(&B);
  dense_dispose(&TB);

  /* Exercise 3 */
  printf(" %6s %14s %14s\n", "n", "factorise (s)", "solve (s)");
  for (int n = 100; n <= 1600; n *= 2) {
  struct DenseMatrix B;
  dense_initialize(&B, n); random_dd_matrix(&B);
  double *y = malloc(n * sizeof(double));
  double t0 = seconds();
  lu_decompose(&B);
  double t1 = seconds();
  for (int r = 0; r < 100; ++r) { /* 100 solves: one is too fast to measure */
  for (int i = 0; i < n; ++i) y[i] = 1.0;
  lu_solve(&B, y);
  }
  double t2 = seconds();
  printf(" %6d %14.4f %14.6f\n", n, t1- t0, (t2- t1) / 100);
  free(y); dense_dispose(&B);
  }

  /* Exercise 4 */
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

  /* Exercise 5 */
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
  dense_dispose(&A); dense_dispose(&T);

  // second matrix of Exercise 4, with pivoting
  double x4[2] = {1, 2};
  int perm2[2];
  dense_initialize(&T, 2); dense_set(&T, v2);
  lu_pivot(&T, perm2); lu_pivot_solve(&T, perm2, x4);
  print_vector("[eps 1; 1 1], with pivoting: x", x4, 2);
  dense_dispose(&T);

  // random matrix of size 100, without and with pivoting
  int perm100[100];
  double y100[100];
  dense_initialize(&B, 100);
  random_matrix(&B);
  for (int i = 0; i < 100; i++) {
    x100[i] = 1.0;
    y100[i] = 1.0;
  }

  dense_copy(&TB, &B);
  lu_decompose(&TB); lu_solve(&TB, x100);
  printf("Residual without pivoting: %e\n", residual(&B, x100, b));
  dense_dispose(&TB);

  dense_copy(&TB, &B);
  lu_pivot(&TB, perm100); lu_pivot_solve(&TB, perm100, y100);
  printf("Residual with pivoting: %e\n", residual(&B, y100, b));
  dense_dispose(&TB);
  dense_dispose(&B);

  /* Exercise 6 */
  for (int first = 1; first >= 0; --first) {
    dense_initialize(&A, 8); arrow_matrix(&A, first); dense_print(&A);
    int before = count_nonzeros(&A);
    lu_decompose(&A);
    printf(" first = %d: %d nonzeros in A, %d in T\n", first, before,
           count_nonzeros(&A));
    dense_dispose(&A);
  }

  return 0;
}
