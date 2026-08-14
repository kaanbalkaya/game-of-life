#include <SDL3/SDL.h>
#include <SDL3/SDL_keyboard.h>

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#include "types.h"
#include "cell.h"
#include "pixel.h"
#include "world.h"


#define cell_COUNT 40

color_t framebuffer[WIDTH*HEIGHT];

cell_t* world[WIDTH/EDGE_SIZE][HEIGHT/EDGE_SIZE];


int main(){
    srand(time(NULL));
    SDL_Window *window=NULL;
    SDL_Renderer *renderer=NULL;
    SDL_Texture *texture=NULL;
    SDL_Event event;

    if(!SDL_Init(SDL_INIT_VIDEO)){
        fprintf(stderr, "sdl init error!! %s", SDL_GetError());
        return EXIT_FAILURE;
    }


    window=SDL_CreateWindow("", WIDTH*SCALE_RATE, HEIGHT*SCALE_RATE, 0);
    if(window==NULL){
        fprintf(stderr, "window error!! %s", SDL_GetError());
        SDL_Quit();
        return EXIT_FAILURE;
    }

    renderer=SDL_CreateRenderer(window, NULL);
    if(renderer==NULL){
        fprintf(stderr, "renderer error!! %s", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return EXIT_FAILURE;
    }
    
    texture=SDL_CreateTexture(renderer, SDL_PIXELFORMAT_XRGB8888, SDL_TEXTUREACCESS_STREAMING, WIDTH, HEIGHT);
    if(texture==NULL){
        fprintf(stderr, "texture error!! %s", SDL_GetError());
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        SDL_Quit();
        return EXIT_FAILURE;
    }

    

    SDL_SetTextureScaleMode(texture, SDL_SCALEMODE_NEAREST);

   
    init_world(world);
    

    uint8_t is_running=true;
    int generation=0;
    while(is_running){
        ++generation;
        while(SDL_PollEvent(&event)){


            switch(event.type){
                case SDL_EVENT_QUIT:
                    is_running=false;
                    break;

                case SDL_EVENT_KEY_DOWN:
                    printf("key pressed : ");
                    if(event.key.key==SDLK_UP)

                        printf("up\n");
                        fflush(stdin);
                    break;
                default:
                    break;
            }
        }
       

        for (int i=0;i<WIDTH/EDGE_SIZE;++i){
            for(int j=0; j<HEIGHT/EDGE_SIZE;++j){
                draw_cell(framebuffer,world[i][j]);
            }
        }
           
       
        SDL_UpdateTexture(texture, NULL,framebuffer, WIDTH*sizeof(uint32_t));
        SDL_RenderClear(renderer);
        SDL_RenderTexture(renderer,texture,NULL,NULL);
        SDL_RenderPresent(renderer);
        sleep(1);
        next_generation(world);
        printf("generation : %d\r\b", generation);
        fflush(stdout);
    }
  
    SDL_DestroyTexture(texture);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

     for (int i=0;i<WIDTH/EDGE_SIZE;++i){
            for(int j=0; j<HEIGHT/EDGE_SIZE;++j){
                free(world[i][j]);
            }
        }
   
  
    return EXIT_SUCCESS;

}