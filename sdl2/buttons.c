#include <SDL2/SDL.h>
#include <stdlib.h>

typedef struct {
    SDL_Rect rect;
    SDL_Color color;
    int is_pressed;
} button;

SDL_Window* window = NULL;
SDL_Renderer* renderer = NULL;

int main() {
    if (SDL_Init(SDL_INIT_EVERYTHING) != 0) {
        return EXIT_FAILURE;
    }
    window = SDL_CreateWindow("Testing buttons", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                              800, 600, 0);
    if (!window) {
        return EXIT_FAILURE;
    }

    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (!renderer) {
        return EXIT_FAILURE;
    }

    int running = 1;
    SDL_Event e;
    while (running) {
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT) {
                running = 0;
            }

            // canvas
            SDL_SetRenderDrawColor(renderer, 18, 18, 18, 255);
            SDL_RenderClear(renderer);

            button btn = {{0, 0, 200, 60}, {0xFF, 0, 0, 0xFF}, 0};

            SDL_RenderPresent(renderer);
            SDL_Delay(16);
        }
    }

    return 0;
}
