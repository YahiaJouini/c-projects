#include <SDL2/SDL.h>
#include <SDL2/SDL_error.h>
#include <SDL2/SDL_events.h>
#include <SDL2/SDL_keyboard.h>
#include <SDL2/SDL_keycode.h>
#include <SDL2/SDL_render.h>
#include <SDL2/SDL_timer.h>
#include <SDL2/SDL_video.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

/*
 some understanding: 

 #include -> this literally copy pastes the code in the included file into the current file
 that's why you get duplicate errors if you have same namings accross included files

 #define / macro -> a macro is a preprocessor symbol that the preprocessor replaces with some content before compilation! example : #define PI 3.14 -> the preprocessor before compilatoin replaces every instance of PI with the number 3.14 (macros are not variables,not types, not stored in memory like variables, the are purely text for the compiler)

 VERY IMPORTANT : 
#if / #ifdef / #ifndef / #elif .. -> conditional compilation directives that enclude or exclude code blocks before compilation depending on some macros (some macros are pre defined by c preprocessors like the os type: _WIN32, __linux__ ...). those are used to target a specific piece of code to be compiled depending on some macros.
example : you have a project that needs specific libraries for each os, you wrap in preprocessor conditions, then the preprocessor resolves the condition and then sends the compilor the appropriate block of code depending on the condition


#pragma once -> include the header file only once -> tells the compiler/preprocessor if two files including the smae library/file only include it once


 basically we use macros for different reasons but the major one is each operating system has it's own definition of things, macros allow us to udjust for those things. (even pre defined macros on stdlib or any library account for that stuff, e.g EXIT_FAILURE on windows have different code convention that on linux)
 */

#define WINDOW_TITLE "testing sdl2"
#define SCREEN_HEIGHT 600
#define SCREEN_WIDTH 800

typedef struct Game {
    SDL_Window* window;
    SDL_Renderer* renderer;
} Game;

bool sdl_initialize(Game* game);
void game_cleanup(Game* game, int exit_code);

int main() {
    Game game = {.window = NULL, .renderer = NULL};
    if (sdl_initialize(&game)) {
        // predefined in stdlib
        game_cleanup(&game, EXIT_FAILURE);
    }

    while (true) {
        // no issue defining it here. it is extremely cheap operation on the processor, to allocate and free memory from the stack.
        // in c variable life cycle is tied to it's scope and storage class (heap or stack) (so when event is out of scope it is freed from the stack)
        // dynamically allocated variables (malloc) are stored on the heap, so it is NECESSARY to manually free them to prevent memory leaks, the life type of heap variables is not tied to the scope!!
        SDL_Event event;

        // this will loop over all the events poll (any event possible) and check wich is triggered and add it to our event variable
        while (SDL_PollEvent(&event)) {
            switch (event.type) {
                case SDL_QUIT:
                    game_cleanup(&game, EXIT_SUCCESS);
                    break;

                case SDL_KEYDOWN:
                    switch (event.key.keysym.sym) {
                        case SDLK_ESCAPE:
                            game_cleanup(&game, EXIT_SUCCESS);
                            break;
                        default:
                            break;
                    }
                    break;
                default:
                    break;
            };
        }
        // clears the current renreding target with the drawing color
        // kinda like when you paint on a board you need to paint the background first
        // checking for failure is generally useless because we are rendering our game about 60 times a second, so one fail won't affect our game that much
        SDL_RenderClear(game.renderer);
        // update the screen with any rendering performed since the previous call
        SDL_RenderPresent(game.renderer);

        // loop will render 60 times a second (16ms -> 1000ms/60)
        SDL_Delay(16);
    }

    game_cleanup(&game, EXIT_SUCCESS);
    printf("All successfull");
    return 0;
}

void game_cleanup(Game* game, int exit_status) {
    SDL_DestroyRenderer(game->renderer);
    SDL_DestroyWindow(game->window);
    SDL_Quit();
    exit(exit_status);
}

bool sdl_initialize(Game* game) {
    if (SDL_Init(SDL_INIT_EVERYTHING)) {
        // writes to process error file descriptor
        // same as perror(message)
        fprintf(stderr, "Error initializing SDL: %s\n", SDL_GetError());
        return true;
    }

    game->window = SDL_CreateWindow(WINDOW_TITLE, SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                                    SCREEN_WIDTH, SCREEN_HEIGHT, 0);

    if (game->window == NULL) {
        fprintf(stderr, "Error creating WINDOW: %s\n", SDL_GetError());
        return true;
    }

    // SDL_RENDERER_ACCELERATED: Uses hardware acceleration (GPU) if possible. This is generally preferred for performance.
    game->renderer = SDL_CreateRenderer(game->window, -1, SDL_RENDERER_ACCELERATED);

    if (game->renderer == NULL) {
        fprintf(stderr, "Error creating renderer: %s\n", SDL_GetError());
        return true;
    }

    return false;
}
