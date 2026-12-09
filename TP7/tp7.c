/*
 * TP 7 -- Iterative methods: stationary methods, CG and PCG, GMRES.
 *
 * Compile:  gcc -Wall tp7.c -o tp7 -lm      (-lm: mathematical functions sqrt, sin, cos, ...)
 * Run:      ./tp7
 *
 * Part 0 is provided: tridiagonal matrices, vectors, test problems.
 * Parts 1 and 2 correspond to Parts I and II of the sheet: complete the functions marked TODO.
 * In main(), at the end of the file, add the lines given in each exercise of the sheet.
 */
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>

#define PI 3.14159265358979323846

/* ======================================================================================
 * Part 0 (provided). Tridiagonal matrices and vectors.
 * ====================================================================================== */

/* An n x n tridiagonal matrix, stored by its three diagonals (indices start at 0):
 *   a[i] = A(i, i-1)  (below the diagonal, a[0] is not used),
 *   d[i] = A(i, i)    (diagonal),
 *   c[i] = A(i, i+1)  (above the diagonal, c[n-1] is not used).                          */
struct Tridiag {
  int n;
  double *a, *d, *c;
};

int tridiag_initialize(struct Tridiag *A, int n)
{
  A->n = n;
  A->a = calloc(n, sizeof(double));
  A->d = calloc(n, sizeof(double));
  A->c = calloc(n, sizeof(double));
  if (A->a == NULL || A->d == NULL || A->c == NULL) {
    return -1;
  }
  return 0;
}

void tridiag_dispose(struct Tridiag *A)
{
  free(A->a);
  free(A->d);
  free(A->c);
}

/* y = A x */
void tridiag_matvec(const struct Tridiag *A, const double *x, double *y)
{
  int n = A->n;
  for (int i = 0; i < n; i++) {
    y[i] = A->d[i] * x[i];
    if (i > 0) y[i] += A->a[i] * x[i - 1];
    if (i < n - 1) y[i] += A->c[i] * x[i + 1];
  }
}

/* A new vector of n zeros (to release with free). */
double *vec_new(int n) { return calloc(n, sizeof(double)); /*initializes at 0 */ }

/* Zeros out the passed vetor (for all x, x = 0) */
void vec_zero(double *x, int n)
{
  for (int i = 0; i < n; i++) x[i] = 0.0;
}

/* dot product between vectors x and y */
double dot(const double *x, const double *y, int n)
{
  double s = 0.0;
  for (int i = 0; i < n; i++) s += x[i] * y[i];
  return s;
}
/* Calculates the L2 norm of the vectors (Sqrt(sum(x^2)))*/
double norm2(const double *x, int n) { return sqrt(dot(x, x, n)); }

/* Relative residual ||b - A x|| / ||b|| (2-norm). */
double rel_residual(const struct Tridiag *A, const double *b, const double *x)
{
  int n = A->n;
  double r2 = 0.0;
  for (int i = 0; i < n; i++) {
    double s = b[i] - A->d[i] * x[i];
    if (i > 0) s -= A->a[i] * x[i - 1];
    if (i < n - 1) s -= A->c[i] * x[i + 1];
    r2 += s * s;
  }
  return sqrt(r2) / norm2(b, n);
}

/* max_i |x_i - y_i| */
double max_diff(const double *x, const double *y, int n)
{
  double m = 0.0;
  for (int i = 0; i < n; i++)
    if (fabs(x[i] - y[i]) > m) m = fabs(x[i] - y[i]);
  return m;
}

/* Right-hand side b_i = h^2 (source f = 1) 
 * and exact solution u_i = x_i (1 - x_i) / 2 of the
 * discrete problem -u_{i-1} + 2 u_i - u_{i+1} = h^2, with x_i = (i+1) h, h = 1/(N+1). */
void model_rhs(int N, double *b, double *u)
{
  double h = 1.0 / (N + 1);
  for (int i = 0; i < N; i++) {
    double x = (i + 1) * h; // defines points on grid
    b[i] = h * h; //known vector is h^2
    if (u) u[i] = x * (1.0 - x) / 2.0; // known solution
  }
}

/* Provided (Exercise 3). Spectral radius of the SOR iteration matrix for the 1D Laplacian of size N
 * (Young's formula, with mu = rho_J = cos(pi h)):
 *   rho(omega) = ((omega mu + sqrt(omega^2 mu^2 - 4 (omega - 1))) / 2)^2  if omega <= omega_opt,
 *   rho(omega) = omega - 1                                              if omega >= omega_opt,
 * where omega_opt = 2 / (1 + sin(pi h)) is the value where the square root vanishes. */
double sor_rho(int N, double omega)
{
  double mu = cos(PI / (N + 1)), disc = omega * omega * mu * mu - 4.0 * (omega - 1.0);
  if (disc <= 0.0) return omega - 1.0;
  double s = (omega * mu + sqrt(disc)) / 2.0;
  return s * s;
}

/* Provided (Exercise 3). Draws with gnuplot the curves y[0], ..., y[m-1] (n values each) against
 * x, with the titles given in one string separated by commas, and a log scale on the vertical
 * axis if logy = 1. If gnuplot is not installed, prints a few values instead.
 * (You do not need to read how it works.) */
#ifdef _WIN32
#define popen _popen
#define pclose _pclose
#define NO_OUTPUT "NUL"
#else
#define NO_OUTPUT "/dev/null"
#endif
void plot(int n, const double *x, int m, double *y[], const char *titles, int logy)
{
  if (system("gnuplot --version > " NO_OUTPUT " 2>&1") != 0) {
    printf("  (gnuplot not found, some values instead: %s)\n", titles);
    for (int i = 0; i < n; i += (n + 4) / 5) {
      printf("  %8.3g", x[i]);
      for (int j = 0; j < m; j++) printf(" %10.2e", y[j][i]);
      printf("\n");
    }
    return;
  }
  static int plot_id = 0;
  fflush(stdout);
  FILE *gp = popen("gnuplot", "w");
  fprintf(gp, "set terminal pngcairo size 800,600\n");
  fprintf(gp, "set output 'plot_%d.png'\n", ++plot_id);
  if (logy) fprintf(gp, "set logscale y\n");
  fprintf(gp, "plot");
  for (int j = 0; j < m; j++) {
    int len = strcspn(titles, ",");                 /* length of the j-th title */
    fprintf(gp, "%s '-' with lines title '%.*s'", j > 0 ? "," : "", len, titles);
    titles += len + (titles[len] == ',');
  }
  fprintf(gp, "\n");
  for (int j = 0; j < m; j++) {
    for (int i = 0; i < n; i++) fprintf(gp, "%g %g\n", x[i], y[j][i]);
    fprintf(gp, "e\n");
  }
  pclose(gp);
}

/* Right-hand side for a heat source f(x) = x (Exercise 5): b_i = h^2 x_i. The exact solution of
 * the discrete problem is u_i = x_i (1 - x_i^2) / 6 (finite differences are exact for this
 * cubic polynomial). */
void ramp_rhs(int N, double *b, double *u)
{
  double h = 1.0 / (N + 1);
  for (int i = 0; i < N; i++) {
    double x = (i + 1) * h;
    b[i] = h * h * x;
    if (u) u[i] = x * (1.0 - x * x) / 6.0;
  }
}

/* Convection-diffusion (Exercise 6): -u'' + gamma u' = 1, centred differences, multiplied by
 * h^2: A(i,i-1) = -1 - gamma h/2, A(i,i) = 2, A(i,i+1) = -1 + gamma h/2. Not symmetric. */
void convection_diffusion_1d(struct Tridiag *A, double gamma)
{
  int N = A->n;
  double h = 1.0 / (N + 1);
  for (int i = 0; i < N; i++) {
    A->a[i] = -1.0 - gamma * h / 2.0;
    A->d[i] = 2.0;
    A->c[i] = -1.0 + gamma * h / 2.0;
  }
}

/* ======================================================================================
 * Part 1 (Part I of the sheet). Stationary methods.
 * ====================================================================================== */

/* Exercise 1. Fills A (already allocated, size N) with the 1D Laplacian:
 * 2 on the diagonal, -1 above and below. */
void laplacian_1d(struct Tridiag *A)
{
    for(int i=0; i < A->n; i++){
      A->d[i] = 2.0;
      A->a[i] = -1.0;
      A->c[i] = -1.0;
    }

}

/* Exercise 2. Jacobi method, starting from the vector x given on input. Stops when
 * ||b - A x|| / ||b|| <= tol, or after maxit iterations. On output, x contains the last
 * iterate. Returns the number of iterations. */
int jacobi(const struct Tridiag *A, const double *b, double *x, double tol, int maxit)
{
  /* TODO: while k < maxit and rel_residual(A, b, x) > tol:
   *         compute the new iterate in an auxiliary array xn (allocated once, with vec_new):
   *           xn[i] = (b[i] - a[i] x[i-1] - c[i] x[i+1]) / d[i]   (no x[-1], no x[n]),
   *         copy xn into x, and increase k.
   * Free xn and return k.                                                              */
  int n = A->n;
  
  double *xn = vec_new(n);

  int k = 0;
  while(k < maxit && rel_residual(A,b,x) > tol){
    // update each vector x entry
    for (int i = 0; i < n; i++){
      // isolate first and last iterate
      double left = (i > 0) ? A->a[i] * x[i-1] : 0.0;
      double right = (i < n-1) ? A->c[i] * x[i+1] : 0.0;

      xn[i] = (b[i] - left - right)/ A->d[i];
    }
    memcpy(x,xn,n * sizeof(double));
    k++;
  }
  free(xn);
  return k;
}

/* Exercise 2. SOR method with parameter omega (omega = 1: Gauss-Seidel), in place. Same
 * conventions as jacobi. */
int sor(const struct Tridiag *A, const double *b, double *x, double omega, double tol, int maxit)
{
  /* TODO: as in jacobi, but update x[i] directly in x (no auxiliary array):
   *         gs = (b[i] - a[i] x[i-1] - c[i] x[i+1]) / d[i],
   *         x[i] = (1 - omega) x[i] + omega gs.                                         */
  int n = A->n;
  

  int k = 0;
  while(k < maxit && rel_residual(A,b,x) > tol){
    // update each vector x entry
    for (int i = 0; i < n; i++){
      // isolate first and last iterate
      double left = (i > 0) ? A->a[i] * x[i-1] : 0.0;
      double right = (i < n-1) ? A->c[i] * x[i+1] : 0.0;

      double gs = (b[i] - left - right) / A->d[i];

      x[i] = (1 - omega) * x[i] + omega * gs;
    }
    k++;
  }
  return k;
}

/* ======================================================================================
 * Part 2 (Part II of the sheet). Krylov methods: CG, PCG, GMRES.
 * ====================================================================================== */

/* Exercise 4. Conjugate gradient (Algorithm 4.3), starting from x given on input. Stops when
 * ||r|| <= tol ||b||, or after maxit iterations. Returns the number of iterations. */
int cg(const struct Tridiag *A, const double *b, double *x, double tol, int maxit)
{
  /* TODO: allocate r, p, Ap with vec_new; r = p = b - A x; then, while k < maxit and
   * ||r|| > tol ||b||:
   *   Ap = A p,  alpha = (r,r) / (p,Ap),  x = x + alpha p,  r = r - alpha Ap,
   *   beta = (r_new, r_new) / (r_old, r_old),  p = r + beta p,  k = k + 1.
   * Keep (r,r) in a variable, to compute it only once per iteration. Free and return k. */
  int n = A->n;

  double *r = vec_new(n);
  double *p = vec_new(n);
  double *Ap = vec_new(n);
  //p = Ax
  tridiag_matvec(A,x,p);
  for (int i = 0; i < n; i++){
    r[i] = p[i]; // copy p to r
    p[i] = b[i] - p[i]; // b - Ax
    r[i] = b[i] - r[i]; // b - Ax
  }

  int k = 0;
  double alpha = 0.0;
  double beta = 0.0;
  double dot_r = dot(r, r, n);
  while(k < maxit && rel_residual(A,b,x) > tol){
    tridiag_matvec(A,p,Ap);
    alpha = dot_r / dot(p, Ap, n);
    for (int i = 0; i < n; i++){
      x[i] += alpha * p[i];
      r[i] -= alpha * Ap[i];
    }
    double dot_r_new = dot(r,r,n);
    beta = dot_r_new / dot_r;
    dot_r = dot_r_new;
    for (int i = 0; i < n; i++){
    p[i] = r[i] + beta * p[i];
    }
    k++;
  }
  free(r);
  free(p);
  free(Ap);
  return k;
}

/* A preconditioner computes z = M^{-1} r. */
typedef void (*Preconditioner)(const struct Tridiag *A, const double *r, double *z);

/* Provided: M = identity, z = r (PCG is then exactly CG). */
void prec_identity(const struct Tridiag *A, const double *r, double *z)
{
  for (int i = 0; i < A->n; i++) z[i] = r[i];
}

/* Exercise 5. Symmetric Gauss-Seidel preconditioner: M = (D - E) D^{-1} (D - F), i.e. one
 * Gauss-Seidel sweep forwards (i = 0, ..., n-1), then one backwards (i = n-1, ..., 0). */
void prec_sgs(const struct Tridiag *A, const double *r, double *z)
{
  /* TODO: forwards, for i = 0, ..., n-1:   z[i] = (r[i] - a[i] z[i-1]) / d[i]   (no z[-1]);
   *       backwards, for i = n-2, ..., 0:  z[i] = z[i] - c[i] z[i+1] / d[i].             */
  int n = A->n;
  for (int i = 0; i < n; i++){
    double right = (i > 0) ? A->a[i] * z[i-1] : 0.0; //(no z[-1]);
    z[i] = (r[i] - right) / A->d[i];
  }
  for (int i = n-2; i >= 0; i--){
    //no need to handle n-1 because in that case 0/d[i] = 0 so z[i] = z[i] aniways
    z[i] = z[i] - A->c[i] * z[i+1] / A->d[i];
  }
}

/* Exercise 5. Preconditioned conjugate gradient (Algorithm 4.5), same conventions as cg. */
int pcg(const struct Tridiag *A, const double *b, double *x, Preconditioner M, double tol,
        int maxit)
{
  /* TODO: copy cg and add z = M^{-1} r, computed by M(A, r, z):
   *   r = b - A x,  z = M^{-1} r,  d = z;  while k < maxit and ||r|| > tol ||b||:
   *   Ad = A d,  alpha = (r,z) / (d,Ad),  x = x + alpha d,  r = r - alpha Ad,
   *   z = M^{-1} r,  beta = (r,z)_new / (r,z)_old,  d = z + beta d,  k = k + 1.        */
  int n = A->n;

  double *r = vec_new(n);
  double *z = vec_new(n);
  double *d = vec_new(n);
  double *Ad = vec_new(n);

  //vectors initialization
  //d = Ax
  tridiag_matvec(A,x,d);
  for (int i = 0; i < n; i++){
    r[i] = d[i]; // copy d to r
    r[i] = b[i] - r[i]; // b - Ax
  }
  M(A,r,z);
  memcpy(d, z, n * sizeof(double)); // d must be initialized to z = M-1 * r not to r.


  int k = 0;
  double alpha = 0.0;
  double beta = 0.0;
  double dot_rz = dot(r, z, n);
  while(k < maxit && rel_residual(A,b,x) > tol){
    tridiag_matvec(A,d,Ad);
    alpha = dot_rz / dot(d, Ad, n);
    for (int i = 0; i < n; i++){
      x[i] += alpha * d[i];
      r[i] -= alpha * Ad[i];
    }

    //z = M^-1 * r
    M(A,r,z);
    double dot_rz_new = dot(r,z,n);
    beta = dot_rz_new / dot_rz;
    dot_rz = dot_rz_new;
    for (int i = 0; i < n; i++){
    d[i] = z[i] + beta * d[i];
    }
    k++;
  }
  free(r);
  free(d);
  free(z);
  free(Ad);
  return k; 
}

/* Storage for Arnoldi: V contains K+1 vectors of size n, vector j starting at V + j*n;
 * H is the (K+1) x K Hessenberg matrix, entry (i,j) stored in H[i*K + j]. */

/* Provided. Solves the small least-squares problem min_y || beta e_1 - H_k y ||, where H_k is
 * the (k+1) x k upper-left block of H (row length K), by Givens rotations (QR). */
void least_squares_hessenberg(const double *H, int K, int k, double beta, double *y)
{
  double *R = malloc((k + 1) * k * sizeof(double)), *g = calloc(k + 1, sizeof(double));
  for (int i = 0; i <= k; i++)
    for (int j = 0; j < k; j++) R[i * k + j] = H[i * K + j];
  g[0] = beta;
  for (int j = 0; j < k; j++) { /* rotation cancelling R(j+1, j) */
    double a = R[j * k + j], b = R[(j + 1) * k + j], r = sqrt(a * a + b * b);
    double cs = a / r, sn = b / r;
    for (int l = j; l < k; l++) {
      double u = R[j * k + l], w = R[(j + 1) * k + l];
      R[j * k + l] = cs * u + sn * w;
      R[(j + 1) * k + l] = -sn * u + cs * w;
    }
    double u = g[j];
    g[j] = cs * u;
    g[j + 1] = -sn * u;
  }
  for (int i = k - 1; i >= 0; --i) { /* back substitution with the triangular part */
    y[i] = g[i];
    for (int l = i + 1; l < k; l++) y[i] -= R[i * k + l] * y[l];
    y[i] /= R[i * k + i];
  }
  free(R); free(g);
}

/* Provided. Checks the output of arnoldi: prints max |(v_i, v_j) - delta_ij| (orthonormality)
 * and max |A V_k - V_{k+1} H_k| (Arnoldi relation (4.4)). */
void check_arnoldi(const struct Tridiag *A, const double *V, const double *H, int K, int k)
{
  int n = A->n;
  double orth = 0.0, rel = 0.0;
  double *Av = vec_new(n);
  for (int i = 0; i <= k; i++)
    for (int j = 0; j <= k; j++)
      orth = fmax(orth, fabs(dot(V + i * n, V + j * n, n) - (i == j)));
  for (int j = 0; j < k; j++) {
    tridiag_matvec(A, V + j * n, Av);
    for (int l = 0; l < n; l++) {
      double s = Av[l];
      for (int i = 0; i <= j + 1; i++) s -= H[i * K + j] * V[i * n + l];
      rel = fmax(rel, fabs(s));
    }
  }
  printf("  k = %d: orthonormality error %.1e, Arnoldi relation error %.1e\n", k, orth, rel);
  free(Av);
}

/* Exercise 6. Arnoldi (Algorithm 4.1, with modified Gram-Schmidt): builds an orthonormal
 * basis v_0, ..., v_k of the Krylov space of A and r0, and the Hessenberg matrix H.
 * At most K steps; stops earlier if h_{j+1,j} < 1e-14 (the Krylov space is then invariant).
 * Returns the number k of steps done. */
int arnoldi(const struct Tridiag *A, const double *r0, int K, double *V, double *H)
{
  /* TODO: set all entries of H to 0, and v_0 = r0 / ||r0||. 
   * For j = 0, ..., K-1:
   *   w = A v_j, computed directly in V + (j+1)*n;
   *   for i = 0, ..., j:  h_ij = (v_i, w),  w = w - h_ij v_i;
   *   h_{j+1,j} = ||w||;  if it is < 1e-14, return j + 1;  otherwise v_{j+1} = w / h_{j+1,j}.
   * Return K.                                                                          */
  int n = A->n;  

  memset(H, 0, (K + 1) * K *sizeof(*H)); //set all entries of H to 0
  double nr0 = norm2(r0, n); // first q0 basis constructed
  for (int i = 0; i < n; i++) V[i] = r0[i] / nr0; // v_0 = r0 / ||r0||
  for (int j = 0; j < K; j++){
    double *w = & V[(j + 1) * n]; //get vj+1
    tridiag_matvec(A,&V[j * n],w); //compute Avj

    for (int i = 0; i <= j; i++){
      double hij = dot(&V[i * n], w, n); // compute hij = <vi, Avj>
      H[i * K + j] = hij; // store it in H matrix
      for(int l = 0; l < n; l++) w[l] -= hij * V[i * n + l]; // update vj+1 (already is Avj) -= sum hij vi
    }
    //h_{j+1,j}, i.e., row j + 1, column j
    double h = norm2(w, n);
    H[(j + 1) * K + j] = h;
    if (h < 1e-14) return j + 1;
    for (int l = 0; l < n; l++) w[l] /= h;
  }  
  return K;
}

/* Exercise 6. Restarted GMRES(K) (Algorithm 4.7), starting from x given on input. Each cycle:
 *   r = b - A x;  stop if ||r|| <= tol ||b||;  k = arnoldi(A, r, K, V, H);
 *   y = solution of min || ||r|| e_1 - H_k y || (least_squares_hessenberg);
 *   x = x + y_0 v_0 + ... + y_{k-1} v_{k-1}.
 * Returns the total number of Arnoldi steps (= matrix-vector products), or -1 if more than
 * maxmv products were needed. */
int gmres(const struct Tridiag *A, const double *b, double *x, int K, double tol, int maxmv)
{
  /* TODO: allocate V ((K+1)*n doubles), H ((K+1)*K doubles), y (K) and r (n); then loop
   * over the cycles as described above, counting the Arnoldi steps in mv. Free and return. */
  int n = A->n;
  double *V = vec_new((K + 1) * n);
  double *H = vec_new((K + 1) * K);
  double *y = vec_new(K);
  double *r = vec_new(n);

  double tol_b = tol * norm2(b, n);
  //vectors initialization
  //r = Ax
  tridiag_matvec(A,x,r);
  for (int i = 0; i < n; i++) r[i] = b[i] - r[i]; // b - Ax
  double beta = norm2(r, n);

  int mv = 0;
  while (mv < maxmv && beta > tol_b){
    int k = arnoldi(A, r, K, V, H);
        mv += k;
        least_squares_hessenberg(H, K, k, beta, y);
        for (int j = 0; j < k; j++)
          for (int i = 0; i < n; i++)
            x[i] += y[j] * V[j * n + i];

    // update residual
    tridiag_matvec(A, x, r);
    for (int i = 0; i < n; i++) r[i] = b[i] - r[i];
    beta = norm2(r, n);
  }

  free(V);
  free(H); 
  free(y);
  free(r);
  return (beta <= tol_b) ? mv : -1;
}

/* ======================================================================================
 * main: add the lines given in each exercise of the sheet.
 * ====================================================================================== */

int main(void)
{
  /* Exercise 1 */
  printf("--- EXERCISE 1 ----\n");

  int N = 50;
  double h = 1.0 / (N + 1), lambda = 2.0 - 2.0 * cos(PI * h);
  struct Tridiag A;
  tridiag_initialize(&A, N); laplacian_1d(&A);
  double *v = vec_new(N), *Av = vec_new(N);
  for (int i = 0; i < N; i++) v[i] = sin(PI * (i + 1) * h); /* v = v_1 */
  tridiag_matvec(&A, v, Av);
  for (int i = 0; i < N; i++) v[i] *= lambda; /* now v = lambda_1 v_1 */
  printf(" lambda_1 = %.6f, error %.1e\n", lambda, max_diff(Av, v, N));
  free(v); free(Av); tridiag_dispose(&A);

  /* Exercise 2 */
  printf("--- EXERCISE 2 ----\n");

  int N2 = 10;
  struct Tridiag A2;
  tridiag_initialize(&A2, N2); laplacian_1d(&A2);
  double *b = vec_new(N2), *u = vec_new(N2), *x = vec_new(N2);
  model_rhs(N2, b, u); /* right-hand side b, exact solution u */
  int k = jacobi(&A2, b, x, 1e-8, 100000);
  printf(" Jacobi: %4d iterations, error %.1e\n", k, max_diff(x, u, N2));
  vec_zero(x, N2);
  k = sor(&A2, b, x, 1.0, 1e-8, 100000);
  printf(" Gauss-Seidel: %4d iterations, error %.1e\n", k, max_diff(x, u, N2));
  free(b); free(u); free(x); tridiag_dispose(&A2);

  /* Exercise 3 */
  printf("--- EXERCISE 3 ----\n");

  {
    int N = 20;
    struct Tridiag A;
    tridiag_initialize(&A, N); laplacian_1d(&A);
    double *b = vec_new(N), *xj = vec_new(N), *xs = vec_new(N);
    model_rhs(N, b, NULL);
    double rho = cos(PI / (N + 1)); double k[1000], rj[1000], pj[1000], rs[1000], ps[1000];
    for (int i = 0; i < 1000; i++) {
    k[i] = i;
    rj[i] = rel_residual(&A, b, xj); pj[i] = pow(rho, i);
    rs[i] = rel_residual(&A, b, xs); ps[i] = pow(rho, 2 * i);
    jacobi(&A, b, xj, 0.0, 1); sor(&A, b, xs, 1.0, 0.0, 1); /* rho_J */
    /* one Jacobi iteration */
    /* one Gauss-Seidel iteration */
    }
    double *y[4] = {rj, pj, rs, ps};
    plot(1000, k, 4, y, "Jacobi,rho_J^k,Gauss-Seidel,rho_J^{2k}", 1);
    double om[199], res[199], rh[199];
    for (int q = 0; q < 199; q++) {
      om[q] = 0.01 * (q + 1); vec_zero(xs, N);
      sor(&A, b, xs, om[q], 0.0, 100); res[q] = rel_residual(&A, b, xs);
      rh[q] = pow(sor_rho(N, om[q]), 100);
      /* omega = 0.01, ..., 1.99 */
      /* 100 SOR iterations */
    }
    double *z[2] = {res, rh};
    plot(199, om, 2, z, "residual after 100 iterations,rho(omega)^{100}", 1);
    free(b); free(xj); free(xs); tridiag_dispose(&A);
    printf("exercise 3 executed. See Saved Plots\n");
  }

  /* Exercise 4 */
  printf("--- EXERCISE 4.1 ----\n");

  {
  int N = 6;
  struct Tridiag A;
  tridiag_initialize(&A, N); laplacian_1d(&A);
  double *b = vec_new(N), *x = vec_new(N);
  for (int i = 0; i < N; i++) b[i] = i + 1; /* b = (1, 2, ..., 6) */
  for (int k = 0; k <= N; k++) {
  vec_zero(x, N);
  cg(&A, b, x, 0.0, k); /* k iterations from x = 0 */
  printf(" k = %d: residual %.1e\n", k, rel_residual(&A, b, x));
  }
  free(b); free(x); tridiag_dispose(&A);
  }

  printf("--- EXERCISE 4.2 ----\n");
  printf(" %5s %8s %6s %6s %10s\n", "N", "Jacobi", "SOR", "CG", "CG error");
  for (int N = 25; N <= 200; N = 2 * N) {
    struct Tridiag A;
    tridiag_initialize(&A, N); laplacian_1d(&A);
    double *b = vec_new(N), *u = vec_new(N), *x = vec_new(N);
    model_rhs(N, b, u);
    double omega = 2.0 / (1.0 + sin(PI / (N + 1)));
    int kj = jacobi(&A, b, x, 1e-8, 1000000);
    vec_zero(x, N);
    int ks = sor(&A, b, x, omega, 1e-8, 1000000);
    vec_zero(x, N);
    int kc = cg(&A, b, x, 1e-8, 10 * N);
    printf(" %5d %8d %6d %6d %10.1e\n", N, kj, ks, kc, max_diff(x, u, N));
    free(b); free(u); free(x); tridiag_dispose(&A);
  }
  


  /* Exercise 5 */
  printf("--- EXERCISE 5.1 ----\n");
  {
    int N = 6;
    struct Tridiag A;
    tridiag_initialize(&A, N); laplacian_1d(&A);
    double *b = vec_new(N), *x = vec_new(N);
    for (int i = 0; i < N; i++) b[i] = i + 1; /* b = (1, 2, ..., 6) */
    for (int k = 0; k <= N; k++) {
      vec_zero(x, N);
      pcg(&A, b, x, prec_identity, 0.0, k); /* k iterations from x = 0 */
      printf(" k = %d: residual %.1e\n", k, rel_residual(&A, b, x));
    }
    free(b); free(x); tridiag_dispose(&A);
  }



  printf("--- EXERCISE 5.3 ----\n");

  printf(" %5s %8s %6s %8s %10s\n", "N", "GS", "CG", "PCG-SGS", "error");
  for (int N = 25; N <= 400; N = 2 * N) {
    struct Tridiag A;
    tridiag_initialize(&A, N); laplacian_1d(&A);
    double *b = vec_new(N), *u = vec_new(N), *x = vec_new(N);
    ramp_rhs(N, b, u); /* source f(x) = x */
    int kg = sor(&A, b, x, 1.0, 1e-8, 1000000);
    vec_zero(x, N);
    int kc = cg(&A, b, x, 1e-8, 10 * N);
    vec_zero(x, N);
    int ks = pcg(&A, b, x, prec_sgs, 1e-8, 10 * N);
    printf(" %5d %8d %6d %8d %10.1e\n", N, kg, kc, ks, max_diff(x, u, N));
    free(b); free(u); free(x); tridiag_dispose(&A);
  }




  /* Exercise 6 */
  printf("--- EXERCISE 6 ----\n");
  {
    int N = 200, Ks[4] = {5, 10, 20, 200};
    struct Tridiag A;
    tridiag_initialize(&A, N); convection_diffusion_1d(&A, 10.0);
    double *b = vec_new(N), *x = vec_new(N);
    model_rhs(N, b, NULL);
    int k = cg(&A, b, x, 1e-8, 2000);
    printf(" CG: %5d iterations, residual %.1e\n", k, rel_residual(&A, b, x));
    for (int q = 0; q < 4; q++) {
      vec_zero(x, N);
      int mv = gmres(&A, b, x, Ks[q], 1e-8, 100000);
      printf(" GMRES(%3d): %4d products\n", Ks[q], mv);
    }
    free(b); free(x); tridiag_dispose(&A);
  }


  return 0;
}
