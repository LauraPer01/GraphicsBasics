#include <SDL3/SDL.h>
#include <stdio.h>
#include <stdlib.h> //standard library header
#include <stdint.h> //standart integer header, to use the uint32_t

#define WIDTH 320 //Defining the size of the window
#define HEIGHT 200

uint32_t framebuffer[WIDTH * HEIGHT]; //Variable type from stinf.h, makes sure the var is 32 bits

void put_pixel(int x, int y, uint32_t color) {
    //So x and y are allways inside the boundaries of the grid
    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) {
        return;
    }
    framebuffer [WIDTH * y + x] = color;
}

/*Fillin the entire window with just one color*/
void clear(uint32_t color) {
    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        framebuffer[i] = color;
    }
}

int main(void) {
    SDL_Window *window; //pointer
    SDL_Renderer *renderer;
    SDL_Texture *texture; 
    SDL_Event event; //not a pointer, an structure

    /*To make sure it's running at 60 FPS*/
    const double target_frame = 1.0/60.0; // --> Each frame should take 0.016 secs aprox

    /*Check if the functions used return some kinf of error*/
    if (!SDL_Init(SDL_INIT_VIDEO)) {
        fprintf(stderr, "SDL Init failed: %s \n", SDL_GetError());
        return EXIT_FAILURE;
    }

    // SDL_Init(SDL_INIT_VIDEO); --> Idk why that works inside the if

    //Creating the window:
    window = SDL_CreateWindow(
        "SDL Framebuffer", //Title of the window
        WIDTH * 4, 
        HEIGHT * 4, 
        0 //No flags: nothing specific for this window
    );

    if (window == NULL) { //In the case it failed to create the pointer
        fprintf(stderr, "SDL_CreateWindow failed: %s \n", SDL_GetError());
        SDL_Quit(); //Undo the SDL_Init process
        return EXIT_FAILURE;
    }

    //Creating the renderer zone:
    renderer = SDL_CreateRenderer(
        window, //The renderer is going to be inside a window, it's asking for the pointer of the window
        NULL //We don't want any specific renderer
    );

    if (renderer == NULL) {
        fprintf(stderr, "SDL_CreateRenderer failed: %s \n", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return EXIT_FAILURE;
    }

    //Creating the texture:
    texture = SDL_CreateTexture(
        renderer, 
        SDL_PIXELFORMAT_XRGB8888, //Each component uses 8bits, X means unused
        SDL_TEXTUREACCESS_STREAMING, //Meaning we want to update out texture later to create animations
        WIDTH,
        HEIGHT
    );

    if (texture == NULL) {
        fprintf(stderr, "SDL_CreateTexture failed: %s \n", SDL_GetError());
        SDL_DestroyRenderer(renderer);
        SDL_DestroyWindow(window);
        SDL_Quit();
        return EXIT_FAILURE;
    }

    SDL_SetTextureScaleMode(texture, SDL_SCALEMODE_NEAREST); //The window was scaled so I also have to scale the texture
    // SDL_SCALEMODE_NEAREST: Uses the nearest neighbor

    uint8_t running = 1; 
    uint32_t frame = 0;

    while (running) {

        //Keep track of the start of the animation
        uint64_t start = SDL_GetPerformanceCounter();

        /* Poll the event: so the user can interact with the window */
        
        /*&event:Passing the adress of the event*/
        while (SDL_PollEvent(&event))  {
            if (event.type == SDL_EVENT_QUIT) {
                running = 0;
            }
        }

        /*Filling the entire window with some color*/
        clear(0x2A2A2A); 

        /* Manipulate the framebuffer */
        int x = frame % 320; //the % protects the x var so it stays inside the 320 range
        int y = HEIGHT/2;
        put_pixel(x, y, 0x00FF00);

        /* Copy the contents of the framebuffer to the texture */
        SDL_UpdateTexture(
            texture,
            NULL, //We want the whole area to be updated not just a rectangle
            framebuffer, //Array that contains the pixels I want to modify
            WIDTH * sizeof(uint32_t) //width of the image in bytes
        );

        /* Display the window and the renderer */
        SDL_RenderClear(renderer); //We want to see a clear renderer inside a window
        SDL_RenderTexture(
            renderer, 
            texture, 
            NULL,
            NULL //We want the entire render
        );
        SDL_RenderPresent(renderer); //Display current renderer

        uint64_t end = SDL_GetPerformanceCounter();

        double enlapsed = (double)(end - start) / (double)SDL_GetPerformanceFrequency();

        //Cap the framerate to 60 FPS
        if (enlapsed < target_frame) {
            SDL_Delay((target_frame - enlapsed) * 1000.0); //Sleep until it reaches the target of 60 FPS
        }

        frame += 1;
    }

    SDL_DestroyTexture(texture);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window); //To destroy this things from memory

    SDL_Quit();

    return EXIT_SUCCESS;
}

