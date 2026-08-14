#ifndef CELL
#include "types.h"


typedef struct cell{
    int x;
    int y;
    color_t color;
    bool alive;
} cell_t;

cell_t* create_cell(int x, int y, bool alive, color_t color);
bool draw_cell(color_t *framebuffer, cell_t* cell_ptr);

#endif