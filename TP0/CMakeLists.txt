cmake_minimum_required(VERSION 3.16)
project(tp0 C)

add_executable(hello hello.c)

add_executable(pascalTriangle pascalTriangle.c)
add_executable(pascalTriangle_malloc pascalTriangle_malloc.c)

add_executable(read_file read_file.c)

add_executable(es_4_2 es_4_2.c)
target_link_libraries(es_4_2 PRIVATE m)
add_executable(es_4_2_malloc es_4_2_malloc.c)
target_link_libraries(es_4_2_malloc PRIVATE m)
