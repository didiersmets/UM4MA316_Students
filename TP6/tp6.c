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
  int N = T->n;
  for (int p=0; p<=N-2;p++){
    double pivot_p = T->a[p*N+p];
    if(pivot_p==0){
      return -1;
    }
    for (int i = p+1; i<=N-1; i++){
      double lip = T->a[i*N+p]/pivot_p;
      T->a[i*N+p] = lip;
      for (int j = p+1; j<=N-1; j++){
        T->a[i*N+j] = T->a[i*N+j] - lip*T->a[p*N+j];
      }
    }
  }

  if (T->a[(N-1)*(N+1)] == 0){
    return -1;
  }
  
  return 0;
     
    
  
  /* TODO: translate Algorithm 2.2 into three nested loops (entry (i,j) is T->a[i*n + j]):
   *   for p = 0, ..., n-2:
   *     if T(p,p) == 0, return -1             (zero pivot: no LU without pivoting)
   *     for each row i > p:
   *       T(i,p) = T(i,p) / T(p,p)            (multiplier, stored in place of the zero)
   *       for each column j > p:
   *         T(i,j) = T(i,j) - T(i,p) * T(p,j)
   * Then check the last pivot T(n-1,n-1) in the same way, and return 0.                */
  
}

/* Solves A x = b, where T contains the LU factorisation of A (Algorithm 2.3).
 * On input, x contains b; on output, x contains the solution. */
void lu_solve(const struct DenseMatrix *T, double *x)
{

    int N = T->n;
    /*Calcul de yi*/
    for (int i=0; i<N; i++){
      for(int j=0; j<i;j++){
        x[i] -= T->a[i*N+j] * x[j];
      }
    }

    /*Calcul de xi*/

    for (int i = N-1; i>=0; i--){
      for (int j = i+1; j<N; j++){
        x[i] -= T->a[i*N+j] * x[j];
      }
      x[i] = x[i]/T->a[i*N+i];
    }
    
  
  /* TODO: 1) forward substitution with L (ones on the diagonal),
   *       2) backward substitution with U.                                              */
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
  int N = T->n;
  for (int i = 0; i<N; i++){
    perm[i] = i;
  }
  
  for (int p = 0; p<=N-1; p++){
    // 1) Recherche de l'indice du maximum
    double maxi = absval(T->a[p*N+p]);
    int q_max = p;
    for (int q = p; q<=N-1; q++){
      if( absval(T->a[q*N+p]) > maxi){
        maxi = absval(T->a[q*N+p]) ;
        q_max = q;
      }
    }
    
    //2) On verifie si c'est pas trop petit

    if (maxi <TOL){ return -1;}

    //3) On échange les lignes p et q_max
    if (q_max!=p){
      double tmp;
      for (int j = 0; j<N; j++){
        tmp = T->a[p*N+j];
        T->a[p*N+j] = T->a[q_max*N+j];
        T->a[q_max*N+j] = tmp;
      }

      int tp;
      tp = perm[p];
      perm[p] = perm[q_max];
      perm[q_max] = tp;
    }

  
  
  
  //4) Elimination de Gauss sur la colonne p

    for (int i = p+1; i<=N-1; i++){
      double lip = T->a[i*N+p]/T->a[p*N+p];
      T->a[i*N+p] = lip;
      for (int j = p+1; j<=N-1; j++){
        T->a[i*N+j] = T->a[i*N+j] - lip*T->a[p*N+j];
      }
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

  
  int N = T->n;
  double * pb = malloc(N*sizeof(double)) ;

  for (int i = 0; i<N; i++){
    pb[i] = x[perm[i]];
  }

  for (int i = 0; i<N; i++){
    x[i] = pb[i];
  }
  free(pb);
  lu_solve(T,x);
}

/* ======================================================================================
 * Part 3 (Exercise 6). Fill-in.
 * ====================================================================================== */

/* Number of entries of T with |T(i,j)| > TOL. */
int count_nonzeros(const struct DenseMatrix *T)
{
  /* TODO */
  int N  = T->n;
  int count = 0; 
  for (int i = 0; i<N; i++){
    for (int j = 0; j<N; j++){
      if( absval(T->a[i*N+j]) > TOL){
        count ++ ;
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
  /* TODO */

    int N = A->n;


    for (int i = 0; i<N; i++){
      
      if (first == 1){
        A->a[i*N] = 1;
        A->a[i] = 1;
      }else{
        A->a[i*N+N-1] = 1;
        A->a[(N-1)*N + i] = 1;
      }
      A->a[i*N+i] = N; 
      
    }
}

/* ======================================================================================
 * main: add the lines given in each exercise of the sheet.
 * ====================================================================================== */

int main(void)
{
  /* Exercise 1 */
printf("------ Exercice 1 ------\n");
double v[9] = {4, 2, 1, 2, 4, 2, 1, 2, 4};
struct DenseMatrix A, T;
dense_initialize(&A, 3); dense_set(&A, v); dense_copy(&T, &A);
int ret = lu_decompose(&T);
printf(" lu_decompose returns %d, T =\n", ret);
dense_print(&T);
printf("\n");
  /* Exercise 2 */
printf("------ Exercice 2 ------\n");
double x[3] = {7, 8, 7};
lu_solve(&T, x);
print_vector("x", x, 3);
printf("\n");

printf("------- Releasing in process --------\n");

dense_dispose(&A);
dense_dispose(&T);

printf("3\n");

dense_initialize(&A,100);
random_dd_matrix(&A);
int cp = dense_copy(&T,&A);
double b[100];
for (int i = 0; i<100;i++){b[i] = 1;}
double x_0[100];
for (int i = 0;i<100;i++){x_0[i] = 1;}
int lu = lu_decompose(&T);
lu_solve(&T,x_0);

printf("Residuals  =  %lf\n", residual(&T,x_0,b));

  /* Exercise 3 */
/*printf(" %6s %14s %14s\n", "n", "factorise (s)", "solve (s)");
for (int n = 100; n <= 1600; n *= 2) {
struct DenseMatrix B;
dense_initialize(&B, n); random_dd_matrix(&B);
double *y = malloc(n * sizeof(double));
double t0 = seconds();
lu_decompose(&B);
double t1 = seconds();
for (int r = 0; r < 100; ++r) { /* 100 solves: one is too fast to measure */
/*for (int i = 0; i < n; ++i) y[i] = 1.0;
lu_solve(&B, y);
}
double t2 = seconds();
printf(" %6d %14.4f %14.6f\n", n, t1- t0, (t2- t1) / 100);
free(y); dense_dispose(&B);
}

printf("1) when n is doubled, the factorise time is multiplie by 10 and the solve time by 4. We notice that the cost are near of our theorical expectations 
  For n = 10**4, the factorise will take 7487 s and the solve time will take 17s
  For n = 10**5, the factorise will take 15712062 s and the solve time will be 1700s");

printf("If we factorise, at each time we have a different handside b, it will take to much time. In fact, the factorise is really heavy in terms of time comparing to the solve ");*/
  
  /* Exercise 4 */
double v1[4]={0,1,1,0};
dense_initialize(&T,2); dense_set(&T,v1);
ret=lu_decompose(&T);
printf(" [01;10]:lu_decomposereturns%d\n",ret);
dense_dispose(&T);
double eps=1e-20,v2[4]={eps,1,1,1},x2[2]={1,2};
dense_initialize(&T,2); dense_set(&T,v2);
lu_decompose(&T); lu_solve(&T,x2);
print_vector("[eps1;11],withoutpivoting:x",x2,2);
dense_dispose(&T);

    /*1) lu_decompose retourne -1 car la matrice en entrée a son premier élément diagonal nul*/
    /*2) Si on comparait à 10^-12, la matrice 10^-13Id n'admettrait pas une telle décomposition, ce qui n'est pas vrai*/
  
  
    /* Exercise 5 */

double v3[9]={1,2,3,2,4,5,3,5,6};
int perm[3];
dense_initialize(&A,3); dense_set(&A,v3); dense_copy(&T,&A);
ret=lu_decompose(&T);
printf(" withoutpivoting:lu_decomposereturns%d\n",ret);
dense_dispose(&T); dense_copy(&T,&A);
ret=lu_pivot(&T,perm);
printf(" withpivoting:lu_pivotreturns%d,perm=%d%d%d,T=\n",ret,perm[0],perm[1],perm[2]);
dense_print(&T);
double x3[3]={6,11,14};
lu_pivot_solve(&T,perm,x3);
print_vector("x",x3,3);







  /* Exercise 6 */
  for(int first=1; first>=0; --first){
    dense_initialize(&A,8); arrow_matrix(&A,first); dense_print(&A);
    int before = count_nonzeros(&A);
    lu_decompose(&A);
    printf(" first=%d:%dnonzerosinA,%dinT\n",first,before,count_nonzeros(&A));
    dense_dispose(&A);
  }

  return 0;
}
