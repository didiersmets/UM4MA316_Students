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
  /* TODO: translate Algorithm 2.2 into three nested loops (entry (i,j) is T->a[i*n + j]):
   *   for p = 0, ..., n-2:
   *     if T(p,p) == 0, return -1             (zero pivot: no LU without pivoting)
   *     for each row i > p:
   *       T(i,p) = T(i,p) / T(p,p)            (multiplier, stored in place of the zero)
   *       for each column j > p:
   *         T(i,j) = T(i,j) - T(i,p) * T(p,j)
   * Then check the last pivot T(n-1,n-1) in the same way, and return 0.                */
  for(int p=0;p<T->n-1;p++){
    if(T->a[p*T->n+p]==0){
      return -1;
    }
    for(int i=T->n-1;i>p;i--){
      T->a[i*T->n+p]/=T->a[p*T->n+p];
      for(int j=T->n-1;j>p;j--){
        T->a[i*T->n+j]-=T->a[i*T->n+p]*T->a[p*T->n+j];
      }
    }
  }
  if(T->a[T->n*T->n+T->n]==0){
      return -1;
  }
  return 0;
}

/* Solves A x = b, where T contains the LU factorisation of A (Algorithm 2.3).
 * On input, x contains b; on output, x contains the solution. */
void lu_solve(const struct DenseMatrix *T, double *b)
{
  /* TODO: 1) forward substitution with L (ones on the diagonal),
   *       2) backward substitution with U.                                              */
  double *v=malloc(sizeof(double)*T->n);
  double *u=malloc(sizeof(double)*T->n);
  for(int j=0;j<T->n;j++){
    v[j]=b[j];
    for(int k=0;k<j;k++){
      v[j]-=T->a[j*T->n+k]*v[k];
    }
  }

  for(int j=T->n-1;j>=0;j--){
    u[j]=v[j];
    for(int k=j+1;k<T->n;k++){
      u[j]-=T->a[j*T->n+k]*u[k];
    }
    u[j]/=T->a[j*T->n+j];
  }
  for(int i=0;i<T->n;i++){
    b[i]=u[i];
  }
  free(u);
  free(v);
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
  double *temp=malloc(sizeof(double)*T->n);
  for(int i=0;i<T->n;i++){
    perm[i]=i;
  }
  for(int p=0;p<T->n-1;p++){
      double r=absval(T->a[p*T->n+p]);
      int c=p;
      for(int q=p;q<T->n;q++){
            if(absval(T->a[q*T->n+p])>r){
              r=absval(T->a[q*T->n+p]);
              c=q;
            }
      }
      if(r<TOL){
        return -1;
      }
      //permutation
      int s=perm[c];
      perm[c]=perm[p];
      perm[p]=s;
      //swap of rows p and q
      for(int i=0;i<T->n;i++){
        temp[i]=T->a[p*T->n+i];
      }
      for(int i=0;i<T->n;i++){
        T->a[p*T->n+i]=T->a[c*T->n+i];
      }
      for(int i=0;i<T->n;i++){
        T->a[c*T->n+i]=temp[i];
      }

      // for(int m=p;m<T->n;m++){
      //   if(T->a[m*T->n+m]==0){
      //     return -1;
      //   }
      for(int i=p+1;i<T->n;i++){
          T->a[i*T->n+p]/=T->a[p*T->n+p];
          for(int j=p+1;j<T->n;j++){
            T->a[i*T->n+j]-=T->a[i*T->n+p]*T->a[p*T->n+j];
          }
        }
  
  }
  free(temp);
  return 0;
}

/* Solves A x = b, where T and perm contain the PLU factorisation of A. On input, x contains
 * b; on output, x contains the solution. Since PA = LU, we solve L U x = P b. */
void lu_pivot_solve(const struct DenseMatrix *T, const int *perm, double *b)
{
  /* TODO: 1) compute P b in an auxiliary array (malloc), entry i being b[perm[i]],
   *       2) copy it into x and free the auxiliary array, 3) call lu_solve.             */
  double *t=malloc(sizeof(double)*T->n);
  for(int i=0;i<T->n;i++){
    t[i]=b[perm[i]];
  }
  for(int i=0;i<T->n;i++){
    b[i]=t[i];
  }
  free(t);
  lu_solve(T,b);  
}

/* ======================================================================================
 * Part 3 (Exercise 6). Fill-in.
 * ====================================================================================== */

/* Number of entries of T with |T(i,j)| > TOL. */
int count_nonzeros(const struct DenseMatrix *T)
{
  int count=0;
  for(int i=0;i<T->n;i++){
    for(int j=0;j<T->n;j++){
      if(absval(T->a[i*T->n+j])>TOL){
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
  for(int i=0;i<A->n;i++){
      A->a[i*A->n+i]=A->n;
    }
  if(first){
    for(int i=1;i<A->n;i++){
      A->a[i]=1;
      A->a[i*A->n]=1;
    }
  }
  else{
    for(int i=1;i<A->n;i++){
      A->a[(A->n-1)*A->n+i]=1;
      A->a[i*A->n+A->n-1]=1;
    }
  }
}

/* ======================================================================================
 * main: add the lines given in each exercise of the sheet.
 * ====================================================================================== */

int main(void)
{
  /* Exercise 1 */
  
  double v[9] = {4, 2, 1, 2, 4, 2, 1, 2, 4};
  struct DenseMatrix A,A_copy, T;
  dense_initialize(&A, 3); dense_set(&A, v); dense_copy(&T, &A);
  int ret = lu_decompose(&T);
  printf(" lu_decompose returns %d, T =\n", ret);
  dense_print(&T);

  /* Exercise 2 */
  double x[3] = {7, 8, 7};
  lu_solve(&T, x);
  print_vector("x", x, 3);
  int n=100;
  double *b=malloc(sizeof(double)*n);
  double *b_copy=malloc(sizeof(double)*n);
  for(int i=0;i<n;i++){
    b[i]=1;
    b_copy[i]=1;
  }
  random_dd_matrix(&A);
  dense_copy(&A_copy, &A);
  ret = lu_decompose(&A);
  printf(" lu_decompose returns %d, T =\n", ret);
  dense_print(&A);
  lu_solve(&A, b);
  double r=residual(&A_copy,b,b_copy);
  printf("The residuel is %.3E \n",r);
  /* Exercise 3 */
  // printf(" %6s %14s %14s\n", "n", "factorise (s)", "solve (s)");
  // for (int n = 100; n <= 1600; n *= 2) {
  //   struct DenseMatrix B;
  //   dense_initialize(&B, n); random_dd_matrix(&B);
  //   double *y = malloc(n * sizeof(double));
  //   double t0 = seconds();
  //   lu_decompose(&B);
  //   double t1 = seconds();
  //   for (int r = 0; r < 100; ++r) {
  //   /* 100 solves: one is too fast to measure */
  //   for (int i = 0; i < n; ++i) y[i] = 1.0;
  //   lu_solve(&B, y);
  // }
  // double t2 = seconds();
  // printf(" %6d %14.4f %14.6f\n", n, t1 - t0, (t2 - t1) / 100);
  // free(y);
  // dense_dispose(&B);
  // }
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
  // random_matrix(&A)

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
