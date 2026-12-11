#include <SDL2/SDL.h>
#include <SDL2/SDL_error.h>
#include <SDL2/SDL_events.h>
#include <SDL2/SDL_keyboard.h>
#include <SDL2/SDL_render.h>
#include <SDL2/SDL_timer.h>
#include <SDL2/SDL_video.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 600
#define PADDLE_WIDTH 12
#define PADDLE_HEIGHT 80
#define BALL_SIZE 12
#define PADDLE_SPEED 6
#define BALL_SPEED 5

typedef struct {
    SDL_Window* window;
    SDL_Renderer* renderer;
} Program;

typedef struct {
    SDL_Rect rect;
} Paddle;

typedef struct {
    SDL_Rect rect;
    float vx;
    float vy;
} Ball;

int init_sdl(Program* prog);
void shutdown(Program* prog, int exit_code);

int main() {
    Program prog = {NULL, NULL};

    if (init_sdl(&prog) == 0) {
        shutdown(&prog, EXIT_FAILURE);
    }

    Paddle left = {{30, WINDOW_HEIGHT / 2 - PADDLE_HEIGHT / 2, PADDLE_WIDTH, PADDLE_HEIGHT}};
    Paddle right = {{WINDOW_WIDTH - 30 - PADDLE_WIDTH, WINDOW_HEIGHT / 2 - PADDLE_HEIGHT / 2,
                     PADDLE_WIDTH, PADDLE_HEIGHT}};
    Ball ball = {{WINDOW_WIDTH / 2 - BALL_SIZE / 2, WINDOW_HEIGHT / 2 - BALL_SIZE / 2, BALL_SIZE,
                  BALL_SIZE},
                 BALL_SPEED,
                 BALL_SPEED};

    SDL_Event e;
    int running = 1;
    while (running) {
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT) {
                running = 0;
            }
        }

        const Uint8* keys = SDL_GetKeyboardState(NULL);

        if (keys[SDL_SCANCODE_W] && left.rect.y > 0) {
            left.rect.y -= PADDLE_SPEED;
        }
        if (keys[SDL_SCANCODE_S] && left.rect.y + left.rect.h < WINDOW_HEIGHT) {
            left.rect.y += PADDLE_SPEED;
        }
        if (keys[SDL_SCANCODE_UP] && right.rect.y > 0) {
            right.rect.y -= PADDLE_SPEED;
        }
        if (keys[SDL_SCANCODE_DOWN] && right.rect.y + right.rect.h < WINDOW_HEIGHT) {
            right.rect.y += PADDLE_SPEED;
        }

        ball.rect.x += ball.vx;
        ball.rect.y += ball.vy;

        if (ball.rect.y <= 0 || ball.rect.y + ball.rect.h >= WINDOW_HEIGHT) {
            ball.vy = -ball.vy;
        }

        if (SDL_HasIntersection(&ball.rect, &left.rect)) {
            ball.vx = -ball.vx;
            ball.rect.x = left.rect.x + left.rect.w;
        }
        if (SDL_HasIntersection(&ball.rect, &right.rect)) {
            ball.vx = -ball.vx;
            ball.rect.x = right.rect.x - ball.rect.w;
        }

        SDL_SetRenderDrawColor(prog.renderer, 18, 18, 18, 255);
        SDL_RenderClear(prog.renderer);

        SDL_SetRenderDrawColor(prog.renderer, 255, 255, 255, 255);
        SDL_RenderFillRect(prog.renderer, &left.rect);
        SDL_RenderFillRect(prog.renderer, &right.rect);
        SDL_RenderFillRect(prog.renderer, &ball.rect);

        SDL_RenderPresent(prog.renderer);
        SDL_Delay(16);
    }

    shutdown(&prog, 0);

    return 0;
}

int init_sdl(Program* prog) {
    if (SDL_Init(SDL_INIT_EVERYTHING) != 0) {
        fprintf(stderr, "Failed to initialize sdl %s", SDL_GetError());
        return 0;
    }

    prog->window = SDL_CreateWindow("ping pong", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                                    WINDOW_WIDTH, WINDOW_HEIGHT, 0);
    if (!prog->window) {
        fprintf(stderr, "Failed to create window %s", SDL_GetError());
        return 0;
    }

    prog->renderer = SDL_CreateRenderer(prog->window, -1, SDL_RENDERER_ACCELERATED);
    if (!prog->renderer) {
        fprintf(stderr, "Failed to create renderer %s", SDL_GetError());
        return 0;
    }

    return 1;
}

void shutdown(Program* prog, int exit_code) {
    SDL_DestroyRenderer(prog->renderer);
    SDL_DestroyWindow(prog->window);
    SDL_Quit();
    exit(exit_code);
}
