cmake_minimum_required(VERSION 3.15)

project(AVL_tree C)

add_executable(test_avl_tree
  src/avl_tree.c
  src/main.c
)

target_include_directories(test_avl_tree PRIVATE include)

add_executable(test_avl_tree_pcb
  src/avl_tree_pcb.c
  src/main_pcb.c
)

target_include_directories(test_avl_tree_pcb PRIVATE include)
