#include "pixel.h"
#include "types.h"

void put_pixel(color_t* framebuffer, int x, int y, color_t color){

    if (x<0 || x>=WIDTH || y<0 || y>=HEIGHT){
        return;
    }
    
    framebuffer[WIDTH * y +x]=color;
}