#include "cell.h"
#include "types.h"
#include "pixel.h"


cell_t* create_cell(int x, int y, bool alive, color_t color){
    
    cell_t* cell_ptr=malloc(sizeof(cell_t));
    if(cell_ptr==NULL)
        return NULL;
    cell_ptr->x=x;
    cell_ptr->y=y;
    cell_ptr->color=color;
    cell_ptr->alive=alive;

    return cell_ptr;
}

bool draw_cell(color_t *framebuffer, cell_t* cell_ptr){
    if (cell_ptr->x+EDGE_SIZE > WIDTH || cell_ptr->y+EDGE_SIZE > HEIGHT)
        return false;
    
    for(int i=0; i<EDGE_SIZE;++i)
        for(int j=0; j<EDGE_SIZE; ++j)
            put_pixel(framebuffer,cell_ptr->x+i,cell_ptr->y+j, cell_ptr->color);
    return true;
}

