#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
struct Vertex{
	double x;
	double y;
};

struct Triangle {
    int v[3];
};

struct Mesh2D {
    int nv;
    struct Vertex *vert;
    int vtx_capacity;

    int nt;
    struct Triangle *tri;
    int tri_capacity;
};

int initialize_mesh2D(struct Mesh2D *m,
                      int vtx_capacity,
                      int tri_capacity)
{
    if (vtx_capacity < 0 || tri_capacity < 0) {
        return 0;
    }

    m->nv = 0;
    m->nt = 0;

    m->vtx_capacity = vtx_capacity;
    m->tri_capacity = tri_capacity;

    m->vert = malloc(vtx_capacity * sizeof(struct Vertex));
    m->tri = malloc(tri_capacity * sizeof(struct Triangle));

    if ((vtx_capacity > 0 && m->vert == NULL) ||
        (tri_capacity > 0 && m->tri == NULL)) {

        free(m->vert);
        free(m->tri);

        m->vert = NULL;
        m->tri = NULL;

        m->vtx_capacity = 0;
        m->tri_capacity = 0;

        return 0;
    }

    return 1;
}

void dispose_mesh2D(struct Mesh2D *m)
{
    free(m->vert);
    free(m->tri);

    m->vert = NULL;
    m->tri = NULL;

    m->nv = 0;
    m->nt = 0;

    m->vtx_capacity = 0;
    m->tri_capacity = 0;
}

double area_mesh2D(struct Mesh2D *m)
{
    int n = m->nt;
    double s = 0.0;

    for (int i = 0; i < n; ++i) {

        struct Vertex A = m->vert[m->tri[i].v[0]];
        struct Vertex B = m->vert[m->tri[i].v[1]];
        struct Vertex C = m->vert[m->tri[i].v[2]];

        s += (B.x - A.x) * (C.y - A.y)
           - (B.y - A.y) * (C.x - A.x);
    }

    return s / 2.0;
}

struct Vertex_3D{
        double x;
        double y;
	double z;
};

struct Triangle_3D {
    int v[3];
};

struct Mesh3D {
    int nv;
    struct Vertex_3D *vert;
    int vtx_capacity;

    int nt;
    struct Triangle_3D *tri;
    int tri_capacity;
};

double volume_mesh3D(struct Mesh3D *m)
{
    int n = m->nt;
    double v = 0.0;

    for (int i = 0; i < n; ++i) {

        struct Vertex_3D A = m->vert[m->tri[i].v[0]];
        struct Vertex_3D B = m->vert[m->tri[i].v[1]];
        struct Vertex_3D C = m->vert[m->tri[i].v[2]];

        double Nx = (B.y - A.y) * (C.z - A.z)
                  - (B.z - A.z) * (C.y - A.y);

        double Ny = (B.z - A.z) * (C.x - A.x)
                  - (B.x - A.x) * (C.z - A.z);

        double Nz = (B.x - A.x) * (C.y - A.y)
                  - (B.y - A.y) * (C.x - A.x);

        double baryx = (A.x + B.x + C.x) / 3.0;
        double baryy = (A.y + B.y + C.y) / 3.0;
        double baryz = (A.z + B.z + C.z) / 3.0;

        v += (baryx * Nx
            + baryy * Ny
            + baryz * Nz) / 6.0;
    }

    return v;
}

int read_mesh2D(struct Mesh2D *m, const char *filename)
{
    FILE *f = fopen(filename, "r");

    if (f == NULL) {
        return 0;
    }

    struct Mesh2D tmp = {0};

    char keyword[256];

    int version = 0;
    int dim = 0;
    int has_vertices = 0;
    int has_triangles = 0;

    while (fscanf(f, "%255s", keyword) == 1) {

        if (keyword[0] == '#') {

            int c;

            while ((c = fgetc(f)) != '\n' && c != EOF) {
            }
        }

        else if (strcmp(keyword, "MeshVersionFormatted") == 0) {

            if (fscanf(f, "%d", &version) != 1) {
                goto error;
            }

            if (version != 1 && version != 2) {
                goto error;
            }
        }

        else if (strcmp(keyword, "Dimension") == 0) {

            if (fscanf(f, "%d", &dim) != 1) {
                goto error;
            }

            if (dim != 2 && dim != 3) {
                goto error;
            }
        }

        else if (strcmp(keyword, "Vertices") == 0) {

            int n_ver;

            if (has_vertices || (dim != 2 && dim != 3)) {
                goto error;
            }

            if (fscanf(f, "%d", &n_ver) != 1 || n_ver <= 0) {
                goto error;
            }

            if (!initialize_mesh2D(&tmp, n_ver, 0)) {
                goto error;
            }

            for (int i = 0; i < n_ver; ++i) {

                double x, y, z = 0.0;
                int ref;

                if (dim == 2) {

                    if (fscanf(f, "%lf %lf %d",
                               &x, &y, &ref) != 3) {
                        goto error;
                    }

                } else {

                    if (fscanf(f, "%lf %lf %lf %d",
                               &x, &y, &z, &ref) != 4) {
                        goto error;
                    }

                    if (fabs(z) > 1e-12) {
                        goto error;
                    }
                }

                tmp.vert[i].x = x;
                tmp.vert[i].y = y;
            }

            tmp.nv = n_ver;
            has_vertices = 1;
        }

        else if (strcmp(keyword, "Triangles") == 0) {

            int n_tri;

            if (!has_vertices || has_triangles) {
                goto error;
            }

            if (fscanf(f, "%d", &n_tri) != 1 || n_tri <= 0) {
                goto error;
            }

            free(tmp.tri);

            tmp.tri = malloc(n_tri * sizeof(struct Triangle));

            if (tmp.tri == NULL) {
                goto error;
            }

            tmp.tri_capacity = n_tri;

            for (int i = 0; i < n_tri; ++i) {

                int a, b, c, ref;

                if (fscanf(f, "%d %d %d %d",
                           &a, &b, &c, &ref) != 4) {
                    goto error;
                }

                if (a < 1 || a > tmp.nv ||
                    b < 1 || b > tmp.nv ||
                    c < 1 || c > tmp.nv) {
                    goto error;
                }

                tmp.tri[i].v[0] = a - 1;
                tmp.tri[i].v[1] = b - 1;
                tmp.tri[i].v[2] = c - 1;
            }

            tmp.nt = n_tri;
            has_triangles = 1;
        }

        else if (strcmp(keyword, "Edges") == 0) {

            int n_edges;

            if (fscanf(f, "%d", &n_edges) != 1 || n_edges < 0) {
                goto error;
            }

            for (int i = 0; i < n_edges; ++i) {

                int a, b, ref;

                if (fscanf(f, "%d %d %d",
                           &a, &b, &ref) != 3) {
                    goto error;
                }
            }
        }

        else if (strcmp(keyword, "End") == 0) {
            break;
        }

        else {
            goto error;
        }
    }

    if (!has_vertices || !has_triangles ||
        version == 0 || ferror(f)) {
        goto error;
    }

    fclose(f);

    dispose_mesh2D(m);
    *m = tmp;

    return 1;

error:

    fclose(f);
    dispose_mesh2D(&tmp);

    return 0;
}

int mesh2D_to_gnuplot(struct Mesh2D *m, const char *filename)
{
    FILE *f = fopen(filename, "w");

    if (f == NULL) {
        return 0;
    }

    for (int i = 0; i < m->nt; ++i) {

        struct Triangle t = m->tri[i];

        for (int j = 0; j < 4; ++j) {

            struct Vertex p = m->vert[t.v[j % 3]];

            fprintf(f, "%.15g %.15g\n", p.x, p.y);
        }

        fprintf(f, "\n");
    }

    return fclose(f) == 0;
}

int write_mesh2D(struct Mesh2D *m, const char *filename)
{
    FILE *f = fopen(filename, "w");

    if (f == NULL) {
        return 0;
    }

    fprintf(f, "MeshVersionFormatted 2\n");
    fprintf(f, "Dimension 2\n\n");

    fprintf(f, "Vertices %d\n", m->nv);

    for (int i = 0; i < m->nv; ++i) {

        fprintf(f, "%.17g %.17g 0\n",
                m->vert[i].x,
                m->vert[i].y);
    }

    fprintf(f, "\nTriangles %d\n", m->nt);

    for (int i = 0; i < m->nt; ++i) {

        fprintf(f, "%d %d %d 0\n",
                m->tri[i].v[0] + 1,
                m->tri[i].v[1] + 1,
                m->tri[i].v[2] + 1);
    }

    fprintf(f, "\nEnd\n");

    int success = !ferror(f);

    if (fclose(f) != 0) {
        return 0;
    }

    return success;
}

int same_mesh2D(struct Mesh2D *m1, struct Mesh2D *m2)
{
    if (m1->nv != m2->nv || m1->nt != m2->nt) {
        return 0;
    }

    for (int i = 0; i < m1->nv; ++i) {

        if (m1->vert[i].x != m2->vert[i].x ||
            m1->vert[i].y != m2->vert[i].y) {

            return 0;
        }
    }

    for (int i = 0; i < m1->nt; ++i) {

        for (int j = 0; j < 3; ++j) {

            if (m1->tri[i].v[j] != m2->tri[i].v[j]) {
                return 0;
            }
        }
    }

    return 1;
}

int test_mesh_file(const char *input,
                   const char *dat_output,
                   const char *mesh_output)
{
    struct Mesh2D m1 = {0};
    struct Mesh2D m2 = {0};

    int success = 0;

    printf("\n===== %s =====\n", input);

    if (!read_mesh2D(&m1, input)) {
        printf("Error reading mesh.\n");
        goto cleanup;
    }

    printf("Vertices: %d\n", m1.nv);
    printf("Triangles: %d\n", m1.nt);
    printf("Signed area: %.10f\n", area_mesh2D(&m1));

    if (!mesh2D_to_gnuplot(&m1, dat_output)) {
        printf("Error creating Gnuplot data.\n");
        goto cleanup;
    }

    printf("Created: %s\n", dat_output);

    if (!write_mesh2D(&m1, mesh_output)) {
        printf("Error writing mesh.\n");
        goto cleanup;
    }

    printf("Created: %s\n", mesh_output);

    if (!read_mesh2D(&m2, mesh_output)) {
        printf("Error reading output mesh.\n");
        goto cleanup;
    }

    if (!same_mesh2D(&m1, &m2)) {
        printf("Round-trip test: FAILED\n");
        goto cleanup;
    }

    printf("Round-trip test: PASSED\n");

    success = 1;

cleanup:

    dispose_mesh2D(&m1);
    dispose_mesh2D(&m2);

    return success;
}

int main(void)
{
    printf("===== TP2: C structs and meshes =====\n");

    /* Exercise 1.4 */

    printf("\n===== Initialization test =====\n");

    struct Mesh2D m = {0};

    if (!initialize_mesh2D(&m, 5, 4)) {
        printf("Initialization failed.\n");
        return EXIT_FAILURE;
    }

    printf("nv: %d\n", m.nv);
    printf("nt: %d\n", m.nt);
    printf("Vertex capacity: %d\n", m.vtx_capacity);
    printf("Triangle capacity: %d\n", m.tri_capacity);

    dispose_mesh2D(&m);

    if (m.vert != NULL || m.tri != NULL ||
        m.nv != 0 || m.nt != 0 ||
        m.vtx_capacity != 0 || m.tri_capacity != 0) {

        printf("Dispose test: FAILED\n");
        return EXIT_FAILURE;
    }

    printf("Dispose test: PASSED\n");


    /* Exercise 1.6 */

    printf("\n===== 3D volume test =====\n");

    struct Vertex_3D vert[4] = {
        {0.0, 0.0, 0.0},
        {1.0, 0.0, 0.0},
        {0.0, 1.0, 0.0},
        {0.0, 0.0, 1.0}
    };

    struct Triangle_3D tri[4] = {
        {{0, 2, 1}},
        {{0, 1, 3}},
        {{0, 3, 2}},
        {{1, 2, 3}}
    };

    struct Mesh3D m3;

    m3.nv = 4;
    m3.nt = 4;

    m3.vtx_capacity = 4;
    m3.tri_capacity = 4;

    m3.vert = vert;
    m3.tri = tri;

    double volume = volume_mesh3D(&m3);

    printf("Computed volume: %.10f\n", volume);
    printf("Expected volume: %.10f\n", 1.0 / 6.0);

    if (!isfinite(volume) ||
        fabs(volume - 1.0 / 6.0) > 1e-12) {

        printf("Volume test: FAILED\n");
        return EXIT_FAILURE;
    }

    printf("Volume test: PASSED\n");


    /* Exercise 1.5 and Exercise 2 */

    if (!test_mesh_file("mesh1-tp2.mesh",
                        "mesh1.dat",
                        "mesh1-output.mesh")) {

        return EXIT_FAILURE;
    }

    if (!test_mesh_file("mesh2-tp2.mesh",
                        "mesh2.dat",
                        "mesh2-output.mesh")) {

        return EXIT_FAILURE;
    }

    printf("\n===== Program completed =====\n");

    return EXIT_SUCCESS;
}

