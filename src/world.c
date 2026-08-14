#include <time.h>
#include "types.h"
#include "world.h"
#include "cell.h"
//cell_t* world[WIDTH/EDGE_SIZE][HEIGHT/EDGE_SIZE];

world_matrix_t create_world(){
    world_matrix_t world=(world_matrix_t)malloc(sizeof(cell_t)*(WIDTH/EDGE_SIZE)*(HEIGHT/EDGE_SIZE));
    return world;
}

void init_world(cell_t* world[WIDTH/EDGE_SIZE][HEIGHT/EDGE_SIZE]){
    for (int i=0;i<WIDTH/EDGE_SIZE;++i){
        for(int j=0; j<HEIGHT/EDGE_SIZE;++j){
            if(rand()%5==0)
                world[i][j]=create_cell(i*EDGE_SIZE,j*EDGE_SIZE,true,ALIVE);
            else
                world[i][j]=create_cell(i*EDGE_SIZE,j*EDGE_SIZE,false,DEATH);
        }
    }
}

void next_generation(cell_t* world[WIDTH/EDGE_SIZE][HEIGHT/EDGE_SIZE]){
    for (int i=0;i<WIDTH/EDGE_SIZE;++i){
        for(int j=0; j<HEIGHT/EDGE_SIZE;++j){
            int neighbours=0;
            for(int k=i-1; k<=i+1;++k){
                for(int l=j-1; l<=j+1; ++l){
                    if((k==i && l==j) || k<0 || l<0 || k>=WIDTH/EDGE_SIZE || l>= HEIGHT/EDGE_SIZE)
                        continue;
                    //->alive özelliği döngü içerisinde değiştirildiği için renk ile kontrol ederiz....
                    //fonksiyonun sonundaki döngüde renk parametreleri güncelleniyor.
                    if(world[k][l]->color==ALIVE)
                        ++neighbours;
                }
            }
            if(world[i][j]->alive==true){
                if(neighbours<2 || neighbours>3){
                    world[i][j]->alive=false;
                }
                                
            }
            else if(neighbours==3){
                world[i][j]->alive=true;
            }
            
        }
    }
    
    for (int i=0;i<WIDTH/EDGE_SIZE;++i){
        for(int j=0; j<HEIGHT/EDGE_SIZE;++j){
            if(world[i][j]->alive==true)
                world[i][j]->color=ALIVE;
            else
                world[i][j]->color=DEATH;
        }
    }
    
}

