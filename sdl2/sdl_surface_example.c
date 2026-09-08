#include <SDL2/SDL.h>
#include <SDL2/SDL_events.h>
#include <SDL2/SDL_pixels.h>
#include <SDL2/SDL_surface.h>
#include <SDL2/SDL_video.h>

struct Program {
    SDL_Window* window;
    /*
     surface is different than renderer, surface is basically a block of pixels stored in RAM. you manually manipulate it pixel by pixel (like if you have an image and want to show it on the surface, you load the image from the disk into ram, then you copy it to the window surface). NOTE SDL_Surface works for simple software rendering.

     while renreder(SDL_Renderer) is introduced in SDL2, has hardware acceleration rendering (GPU), it works by having a texture (block of pixed data stored in SDL_Texture type). and is stored on GPU memory and handled by gpu unlike SDL_Surface. you don't manipulate pixel by pixel directly. used in modern games, fast animations, rendering large amount of graphics. much faster than surfaces for real time rendering because it is handled by gpu
 */
    SDL_Surface* surface;
};

int sdl_initialize(struct Program* program) {
    if (SDL_InitSubSystem(SDL_INIT_EVERYTHING) != 0) {
        return 1;
    }

    program->window = SDL_CreateWindow("My Window", 0, 0, 800, 600, 0);
    if (!program->window) {
        return 1;
    }

    program->surface = SDL_GetWindowSurface(program->window);
    if (!program->surface) {
        return 1;
    }

    return 0;
}

void prog_cleanup(struct Program* program) {
    SDL_DestroyWindowSurface(program->window);
    SDL_DestroyWindow(program->window);
    SDL_Quit();
    exit(0);
}

int main() {
    struct Program program = {.window = NULL, .surface = NULL};
    if (sdl_initialize(&program) == 1) {
        prog_cleanup(&program);
    }
    while (1) {
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            switch (event.type) {
                case SDL_QUIT:
                    prog_cleanup(&program);
                    break;
                default:
                    break;
            };
        }
        Uint32 red = SDL_MapRGB(program.surface->format, 255, 0, 0);
        SDL_FillRect(program.surface, NULL, red);
        SDL_UpdateWindowSurface(program.window);

        SDL_Delay(16);
    }

    prog_cleanup(&program);
    return 0;
}
