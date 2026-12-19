/*
 * TP 6 -- LU factorisation and pivoting.
 *
 * Compile:  gcc -Wall tp6.c -o tp6
 * Run:      ./tp6
 *
 * Part 0 is provided: dense matrices, printing, test matrices, timing.
 * Parts 1 to 3 correspond to the exercises of the sheet: complete the functions
 * marked TODO. In main(), at the end of the file, add the lines given in each
 * exercise of the sheet.
 */
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

/* ======================================================================================
 * Part 0 (provided). Dense matrices.
 * ======================================================================================
 */

#define TOL                                                                    \
  1e-12 /* in lu_pivot and count_nonzeros, |x| < TOL is considered to be zero  \
         */

/* An n x n matrix, stored row after row: entry (i,j) is a[i*n + j], for 0 <=
 * i,j < n. */
struct DenseMatrix {
  int n;
  double *a;
};

double absval(double x) { return x < 0 ? -x : x; }

/* Allocates an n x n matrix filled with zeros. */
int dense_initialize(struct DenseMatrix *A, int n) {
  A->n = n;
  A->a = calloc((size_t)n * n, sizeof(double));
  return A->a ? 0 : -1;
}

void dense_dispose(struct DenseMatrix *A) { free(A->a); }

/* Allocates B and copies A into it. */
int dense_copy(struct DenseMatrix *B, const struct DenseMatrix *A) {
  if (dense_initialize(B, A->n))
    return -1;
  for (int k = 0; k < A->n * A->n; ++k)
    B->a[k] = A->a[k];
  return 0;
}

/* Fills A (already allocated) with the n*n values of the array v, row after
 * row. */
void dense_set(struct DenseMatrix *A, const double *v) {
  for (int k = 0; k < A->n * A->n; ++k)
    A->a[k] = v[k];
}

void dense_print(const struct DenseMatrix *A) {
  for (int i = 0; i < A->n; ++i) {
    printf("   ");
    for (int j = 0; j < A->n; ++j)
      printf(" %8.4g", A->a[i * A->n + j]);
    printf("\n");
  }
}

void print_vector(const char *name, const double *x, int n) {
  printf("  %s =", name);
  for (int i = 0; i < n; ++i)
    printf(" %.6g", x[i]);
  printf("\n");
}

/* max_i |(Ax - b)_i| */
double residual(const struct DenseMatrix *A, const double *x, const double *b) {
  int n = A->n;
  double r = 0.0;
  for (int i = 0; i < n; ++i) {
    double s = -b[i];
    for (int j = 0; j < n; ++j)
      s += A->a[i * n + j] * x[j];
    if (absval(s) > r)
      r = absval(s);
  }
  return r;
}

/* Random matrix with entries in [-1, 1]. */
void random_matrix(struct DenseMatrix *A) {
  for (int k = 0; k < A->n * A->n; ++k)
    A->a[k] = 2.0 * rand() / RAND_MAX - 1.0;
}

/* Random matrix with entries in [-1, 1], plus n+1 on the diagonal: it is
 * strictly diagonally dominant, hence it admits an LU factorisation
 * (Proposition 2.4). */
void random_dd_matrix(struct DenseMatrix *A) {
  int n = A->n;
  random_matrix(A);
  for (int i = 0; i < n; ++i)
    A->a[i * n + i] += n + 1;
}

/* Elapsed processor time in seconds, to measure computing times:
 *   double t0 = seconds();  ... work ...;  double t = seconds() - t0; */
double seconds(void) { return (double)clock() / CLOCKS_PER_SEC; }

/* ======================================================================================
 * Part 1 (Exercises 1 and 2). LU factorisation without pivoting.
 * ======================================================================================
 */

/* In-place LU factorisation, Algorithm 2.2 of the lecture notes. On output, T
 * contains L below the diagonal (the diagonal of L, made of ones, is not
 * stored) and U on and above the diagonal. Returns 0 on success, and -1 if a
 * pivot T(p,p) = 0 is met. */
int lu_decompose(struct DenseMatrix *T) {
  int n = T->n;
  double *a = T->a;

  for (int p = 0; p < n - 1; ++p) {
    double pivot = a[p * n + p];
    if (pivot == 0.0) {
      return -1;
    }

    for (int i = p + 1; i < n; ++i) {
      double mult = a[i * n + p] / pivot;
      a[i * n + p] = mult;

      for (int j = p + 1; j < n; ++j) {
        a[i * n + j] -= mult * a[p * n + j];
      }
    }
  }
  if (a[(n - 1) * n + (n - 1)] == 0.0) {
    return -1;
  }

  return 0;
}

/* Solves A x = b, where T contains the LU factorisation of A (Algorithm 2.3).
 * On input, x contains b; on output, x contains the solution. */
void lu_solve(const struct DenseMatrix *T, double *x) {
  int n = T->n;
  const double *a = T->a;

  for (int i = 0; i < n; ++i) {
    double sum = x[i];
    for (int j = 0; j < i; ++j) {
      sum -= a[i * n + j] * x[j];
    }
    x[i] = sum;
  }
  for (int i = n - 1; i >= 0; --i) {
    double sum = x[i];
    for (int j = i + 1; j < n; ++j) {
      sum -= a[i * n + j] * x[j];
    }
    x[i] = sum / a[i * n + i];
  }
}

/* ======================================================================================
 * Part 2 (Exercise 5). LU factorisation with partial pivoting.
 * ======================================================================================
 */

/* In-place PLU factorisation with partial pivoting, Algorithm 2.4 of the
 * lecture notes. perm (an array of n integers) describes P: on output, row i of
 * PA is row perm[i] of A. Returns 0 on success, and -1 if A is singular (all
 * candidate pivots < TOL). */
int lu_pivot(struct DenseMatrix *T, int *perm) {
  int n = T->n;
  double *a = T->a;

  for (int i = 0; i < n; ++i) {
    perm[i] = i;
  }

  for (int p = 0; p < n; ++p) {
    int q = p;
    double max_val = absval(a[p * n + p]);
    for (int i = p + 1; i < n; ++i) {
      double val = absval(a[i * n + p]);
      if (val > max_val) {
        max_val = val;
        q = i;
      }
    }
    if (max_val < TOL) {
      return -1;
    }
    if (q != p) {
      int tmp_idx = perm[p];
      perm[p] = perm[q];
      perm[q] = tmp_idx;

      for (int j = 0; j < n; ++j) {
        double tmp = a[p * n + j];
        a[p * n + j] = a[q * n + j];
        a[q * n + j] = tmp;
      }
    }
    double pivot = a[p * n + p];
    for (int i = p + 1; i < n; ++i) {
      double mult = a[i * n + p] / pivot;
      a[i * n + p] = mult;
      for (int j = p + 1; j < n; ++j) {
        a[i * n + j] -= mult * a[p * n + j];
      }
    }
  }

  return 0;
}

/* Solves A x = b, where T and perm contain the PLU factorisation of A. On
 * input, x contains b; on output, x contains the solution. Since PA = LU, we
 * solve L U x = P b. */
void lu_pivot_solve(const struct DenseMatrix *T, const int *perm, double *x) {
  int n = T->n;
  double *pb = malloc(n * sizeof(double));
  if (!pb) {
    return;
  }
  for (int i = 0; i < n; ++i) {
    pb[i] = x[perm[i]];
  }
  for (int i = 0; i < n; ++i) {
    x[i] = pb[i];
  }
  free(pb);
  lu_solve(T, x);
}

/* ======================================================================================
 * Part 3 (Exercise 6). Fill-in.
 * ======================================================================================
 */

/* Number of entries of T with |T(i,j)| > TOL. */
int count_nonzeros(const struct DenseMatrix *T) {
  int total = T->n * T->n;
  const double *a = T->a;
  int nnz = 0;
  for (int k = 0; k < total; ++k) {
    if (absval(a[k]) > TOL) {
      ++nnz;
    }
  }

  return nnz;
}

/* Arrow matrix (A already allocated, all entries 0): n on the diagonal and 1 in
 * the first row and the first column if first = 1, in the last row and the last
 * column if first = 0. */
void arrow_matrix(struct DenseMatrix *A, int first) {
  int n = A->n;
  double *a = A->a;
  int idx = first ? 0 : (n - 1);
  for (int k = 0; k < n; ++k) {
    a[idx * n + k] = 1.0;
    a[k * n + idx] = 1.0;
  }
  for (int i = 0; i < n; ++i) {
    a[i * n + i] = (double)n;
  }
}

/* ======================================================================================
 * main: add the lines given in each exercise of the sheet.
 * ======================================================================================
 */

int main(void) {
  /* Exercise 1 */
  double v[9] = {4, 2, 1, 2, 4, 2, 1, 2, 4};
  struct DenseMatrix A, T;
  dense_initialize(&A, 3);
  dense_set(&A, v);
  dense_copy(&T, &A);
  int ret = lu_decompose(&T);
  printf(" lu_decompose returns %d, T =\n", ret);
  dense_print(&T);

  /* Exercise 2 */
  double x[3] = {7, 8, 7};
  lu_solve(&T, x);
  print_vector("x", x, 3);
  dense_dispose(&T);
  dense_dispose(&A);

  int n = 100;
  struct DenseMatrix M, M_lu;
  dense_initialize(&M, n);
  random_dd_matrix(&M);
  dense_copy(&M_lu, &M); /* On garde une copie intacte de M pour le résidu */
  double *b = malloc(n * sizeof(double));
  double *sol = malloc(n * sizeof(double));
  for (int i = 0; i < n; ++i) {
    b[i] = 1.0;
    sol[i] = 1.0;
  }
  lu_decompose(&M_lu);
  lu_solve(&M_lu, sol);
  printf("n = %d, residual = %.3e\n", n, residual(&M, sol, b));
  free(b);
  free(sol);
  dense_dispose(&M_lu);
  dense_dispose(&M);

  /* Exercise 3 */
  printf(" %6s %14s %14s\n", "n", "factorise (s)", "solve (s)");
  for (int size = 100; size <= 1600; size *= 2) {
    struct DenseMatrix B;
    dense_initialize(&B, size);
    random_dd_matrix(&B);
    double *y = malloc(size * sizeof(double));

    double t0 = seconds();
    lu_decompose(&B);
    double t1 = seconds();

    for (int r = 0; r < 100; ++r) {
      for (int i = 0; i < size; ++i) {
        y[i] = 1.0;
      }
      lu_solve(&B, y);
    }
    double t2 = seconds();
    printf(" %6d %14.4f %14.6f\n", size, t1 - t0, (t2 - t1) / 100.0);
    free(y);
    dense_dispose(&B);
  }

  /* Exercise 4 */
  {
    struct DenseMatrix E;
    double mat1[4] = {0.0, 1.0, 1.0, 0.0};
    dense_initialize(&E, 2);
    dense_set(&E, mat1);
    int r1 = lu_decompose(&E);
    printf("[0 1; 1 0]: lu_decompose returns %d\n", r1);
    dense_dispose(&E);

    double eps = 1e-20;
    double mat2[4] = {eps, 1.0, 1.0, 1.0};
    double rhs2[2] = {1.0, 2.0};
    dense_initialize(&E, 2);
    dense_set(&E, mat2);
    lu_decompose(&E);
    lu_solve(&E, rhs2);
    print_vector("[eps 1; 1 1], without pivoting: x", rhs2, 2);
    dense_dispose(&E);
  }

  /* Exercise 5 */
  {
    /* Question 3a */
    double v3[9] = {1, 2, 3, 2, 4, 5, 3, 5, 6};
    int perm3[3];
    struct DenseMatrix A5, T5;
    dense_initialize(&A5, 3);
    dense_set(&A5, v3);
    dense_copy(&T5, &A5);

    int r_no_piv = lu_decompose(&T5);
    printf("without pivoting: lu_decompose returns %d\n", r_no_piv);
    dense_dispose(&T5);

    dense_copy(&T5, &A5);
    int r_piv = lu_pivot(&T5, perm3);
    printf("with pivoting: lu_pivot returns %d, perm = %d %d %d, T =\n", r_piv,
           perm3[0], perm3[1], perm3[2]);
    dense_print(&T5);

    double x3[3] = {6, 11, 14};
    lu_pivot_solve(&T5, perm3, x3);
    print_vector("x", x3, 3);
    dense_dispose(&T5);
    dense_dispose(&A5);

    /* Question 3b */
    double eps = 1e-20;
    double v_eps[4] = {eps, 1.0, 1.0, 1.0};
    double x_eps[2] = {1.0, 2.0};
    int perm2[2];
    dense_initialize(&T5, 2);
    dense_set(&T5, v_eps);
    lu_pivot(&T5, perm2);
    lu_pivot_solve(&T5, perm2, x_eps);
    print_vector("[eps 1; 1 1], with pivoting: x", x_eps, 2);
    dense_dispose(&T5);

    /* Question 4 */
    int n5 = 100;
    struct DenseMatrix R, R_lu, R_plu;
    dense_initialize(&R, n5);
    random_matrix(&R);
    dense_copy(&R_lu, &R);
    dense_copy(&R_plu, &R);

    double *b5 = malloc(n5 * sizeof(double));
    double *x_no_piv = malloc(n5 * sizeof(double));
    double *x_piv = malloc(n5 * sizeof(double));
    int *perm100 = malloc(n5 * sizeof(int));

    for (int i = 0; i < n5; ++i) {
      b5[i] = 1.0;
      x_no_piv[i] = 1.0;
      x_piv[i] = 1.0;
    }

    lu_decompose(&R_lu);
    lu_solve(&R_lu, x_no_piv);

    lu_pivot(&R_plu, perm100);
    lu_pivot_solve(&R_plu, perm100, x_piv);

    printf("random_matrix (n=%d) residual without pivoting: %.3e\n", n5,
           residual(&R, x_no_piv, b5));
    printf("random_matrix (n=%d) residual with pivoting:    %.3e\n", n5,
           residual(&R, x_piv, b5));

    free(b5);
    free(x_no_piv);
    free(x_piv);
    free(perm100);
    dense_dispose(&R_lu);
    dense_dispose(&R_plu);
    dense_dispose(&R);
  }

  /* Exercise 6 */
  {
    struct DenseMatrix Arrow;
    for (int first = 1; first >= 0; --first) {
      dense_initialize(&Arrow, 8);
      arrow_matrix(&Arrow, first);
      dense_print(&Arrow);
      int before = count_nonzeros(&Arrow);
      lu_decompose(&Arrow);
      printf("first = %d: %d nonzeros in A, %d in T\n", first, before,
             count_nonzeros(&Arrow));

      dense_dispose(&Arrow);
    }
  }

  return 0;
}
