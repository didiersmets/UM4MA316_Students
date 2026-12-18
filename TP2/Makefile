CC = cc
CFLAGS = -Wall -Wextra

test_area: src/main.c src/mesh2D.c src/readmesh.c ../include/mesh2D.h
	$(CC) $(CFLAGS) main.c mesh2D.c readmesh.c -o test_area

clean:
	rm -f test_area *.o
