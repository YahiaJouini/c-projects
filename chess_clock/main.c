#include <SDL2/SDL_events.h>
#include <SDL2/SDL_keycode.h>
#include <SDL2/SDL_render.h>
#include <SDL2/SDL_video.h>
#include <time.h>
#include <unistd.h>

#include "SDL2/SDL.h"

// 10 minutes in seconds
#define PLAYER_TIME 1 * 60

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
    // time in seconds
    int p0_time = PLAYER_TIME;
    int p1_time = PLAYER_TIME;

    // current time at this moment
    struct timespec start_time, current_time;
    clock_gettime(CLOCK_MONOTONIC, &start_time);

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

        // poll the current time
        clock_gettime(CLOCK_MONOTONIC, &current_time);

        // /1e9 convert nanosecond back to seconds and get elapsed time in seconds
        double elapsed = (current_time.tv_sec - start_time.tv_sec) +
                         (current_time.tv_nsec - start_time.tv_nsec) / 1e9;

        if (elapsed >= 1.0) {
            if (player == 0 && p0_time > 0)
                p0_time -= 1;
            else if (player == 1 && p1_time > 0)
                p1_time -= 1;

            start_time.tv_sec += 1;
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
