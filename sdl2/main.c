#include <SDL2/SDL.h>
#include <SDL2/SDL_error.h>
#include <SDL2/SDL_render.h>
#include <SDL2/SDL_video.h>
#include <stdbool.h>
#include <stdio.h>

#define WINDOW_TITLE "testing sdl2"
#define SCREEN_HEIGHT 600
#define SCREEN_WIDTH 800

typedef struct Game {
    SDL_Window* window;
    SDL_Renderer* renderer;
} Game;

bool sdl_initialize(Game* game);
void game_cleanup(Game* game);

int main() {
    Game game = {.window = NULL, .renderer = NULL};
    if (sdl_initialize(&game)) {
        game_cleanup(&game);
        exit(1);
    }

    game_cleanup(&game);
    printf("All successfull");
    return 0;
}

void game_cleanup(Game* game) {
    SDL_DestroyRenderer(game->renderer);
    SDL_DestroyWindow(game->window);
    SDL_Quit();
}

bool sdl_initialize(Game* game) {
    if (SDL_Init(SDL_INIT_EVERYTHING)) {
        // writes to process error file descriptor
        // same as perror(message)
        fprintf(stderr, "Error initializing SDL: %s\n", SDL_GetError());
        return true;
    }

    game->window = SDL_CreateWindow(WINDOW_TITLE, SDL_WINDOWPOS_CENTERED,
                                    SDL_WINDOWPOS_CENTERED, SCREEN_WIDTH,
                                    SCREEN_HEIGHT, 0);

    if (game->window == NULL) {
        fprintf(stderr, "Error creating WINDOW: %s\n", SDL_GetError());
        return true;
    }

    // SDL_RENDERER_ACCELERATED: Uses hardware acceleration (GPU) if possible. This is generally preferred for performance.
    game->renderer =
        SDL_CreateRenderer(game->window, -1, SDL_RENDERER_ACCELERATED);

    if (game->renderer == NULL) {
        fprintf(stderr, "Error creating renderer: %s\n", SDL_GetError());
        return true;
    }

    return false;
}
