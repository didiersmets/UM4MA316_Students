struct Vertex {
    double x;
    double y;
};

struct Triangle {
    int trig[3];
};

struct Mesh2D {
    int nv;
    struct Vertex* vert;
    int nt;
    struct Triangle* tri;
};

int initialize_mesh2D(struct Mesh2D* m, int vtx_capacity, int tri_capacity);
void dispose_mesh2D(struct Mesh2D* m);
double area_mesh2D(struct Mesh2D* m);

int read_mesh2D(struct Mesh2D* m, const char* file);
int mesh2D_to_gnuplot(struct Mesh2D* m, const char* file);
int write_mesh2D(struct Mesh2D* m, const char* file);
