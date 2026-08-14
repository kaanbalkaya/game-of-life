#ifndef WORLD

#include "types.h"
#include "cell.h"

typedef  cell_t*** world_matrix_t;


world_matrix_t create_world();

void init_world(cell_t* world[WIDTH/EDGE_SIZE][HEIGHT/EDGE_SIZE]);

void next_generation(cell_t* world[WIDTH/EDGE_SIZE][HEIGHT/EDGE_SIZE]);

#endif