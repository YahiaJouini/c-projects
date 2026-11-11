#include <SDL2/SDL_events.h>
#include <SDL2/SDL_keycode.h>
#include <SDL2/SDL_render.h>
#include <SDL2/SDL_video.h>
#include <unistd.h>

#include "SDL2/SDL.h"

typedef struct {
    SDL_Window* window;
    SDL_Renderer* renderer;
    int width;
    int height;
} Program;

int init_sdl(Program* prog);

void shutdown(Program* prog, int exit_code);

int main(int argc, char** argv) {
    Program prog = {NULL, NULL, 1280, 720};

    if (init_sdl(&prog) == 0) {
        shutdown(&prog, EXIT_FAILURE);
    }

    SDL_Event e;
    int running = 1;
    int player = 0;

    while (running) {
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT) {
                running = 0;
            }
            if (e.type == SDL_KEYDOWN) {
                if (e.key.keysym.sym == SDLK_SPACE) {
                    if (player == 0)
                        player = 1;
                    else
                        player = 0;
                }
            }
        }

        // reset the canvas every frame
        SDL_SetRenderDrawColor(prog.renderer, 0, 0, 70, 255);
        SDL_RenderClear(prog.renderer);

        // center devider
        SDL_SetRenderDrawColor(prog.renderer, 255, 255, 255, 255);
        SDL_RenderDrawLine(prog.renderer, prog.width / 2, 0, prog.width / 2, prog.height);
        SDL_RenderDrawLine(prog.renderer, prog.width / 2 - 1, 0, prog.width / 2 - 1, prog.height);
        SDL_RenderDrawLine(prog.renderer, prog.width / 2 + 1, 0, prog.width / 2 + 1, prog.height);

        SDL_RenderPresent(prog.renderer);
        SDL_Delay(16);
    }

    shutdown(&prog, 0);

    return 1;
}

int init_sdl(Program* prog) {
    // initialize the sdl library, it loads libraries and binds apis with our hardware based on what we need to initialize (in this case everything)
    if (SDL_Init(SDL_INIT_EVERYTHING) != 0) {
        fprintf(stderr, "Failed to initialize sdl %s", SDL_GetError());
        return 0;
    }

    prog->window =
        SDL_CreateWindow("Function Plotter", 0, 0, prog->width, prog->height, SDL_WINDOW_SHOWN);
    if (!prog->window) {
        fprintf(stderr, "Failed to create window %s", SDL_GetError());
        return 0;
    }

    // default rendering driver and the driver uses hardware acceleration
    prog->renderer = SDL_CreateRenderer(prog->window, -1, SDL_RENDERER_ACCELERATED);
    if (!prog->renderer) {
        fprintf(stderr, "Failed to create surface %s", SDL_GetError());
        return 0;
    }

    // draw color on the canvas and clear renderer with that color
    // sets state on the renderer (changes the renderer context)
    if (SDL_SetRenderDrawColor(prog->renderer, 0, 0, 155, 255) != 0) {
        fprintf(stderr, "Failed to draw color on init : %s", SDL_GetError());
        return 0;
    }

    //fills the current back buffer with the draw color
    SDL_RenderClear(prog->renderer);

    return 1;
}

void shutdown(Program* prog, int exit_code) {
    SDL_DestroyRenderer(prog->renderer);
    SDL_DestroyWindow(prog->window);
    SDL_Quit();
    exit(exit_code);
}
