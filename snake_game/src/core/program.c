#include "../../include/program.h"
#include <SDL3/SDL_error.h>
#include <SDL3/SDL_init.h>
#include <SDL3/SDL_oldnames.h>
#include <SDL3/SDL_render.h>
#include <SDL3/SDL_video.h>
#include <stdio.h>
#include <stdlib.h>

// return 0 on success
int init_program(Program *program) {
  if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO) == 1) {
    fprintf(stderr, "Error creating a window : %s", SDL_GetError());
    return EXIT_FAILURE;
  }
  program->window =
      SDL_CreateWindow("Snake Game", program->width, program->height, 0);
  if (!program->window) {
    fprintf(stderr, "Error creating a window : %s", SDL_GetError());
    return EXIT_FAILURE;
  }

  program->renderer = SDL_CreateRenderer(program->window, NULL);

  if (!program->renderer) {
    fprintf(stderr, "Error creating a renderer : %s", SDL_GetError());
    return EXIT_FAILURE;
  }
  return 0;
}

void shutdown(Program *program, int exit_code) {
  SDL_DestroyWindow(program->window);
  SDL_DestroyRenderer(program->renderer);
  SDL_Quit();
  exit(exit_code);
}
