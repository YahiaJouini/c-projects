#include "../include/program.h"
#include <SDL3/SDL_events.h>
#include <SDL3/SDL_render.h>
#include <SDL3/SDL_timer.h>
#include <stdlib.h>

int main(void) {
  Program prog = {1280, 720, NULL, NULL};

  if (init_program(&prog) == EXIT_FAILURE) {
    shutdown(&prog, EXIT_FAILURE);
  }

  int running = 1;
  SDL_Event event;

  while (running) {
    while (SDL_PollEvent(&event)) {
      if (event.type == SDL_EVENT_QUIT) {
        running = 0;
      }
    }
    SDL_RenderClear(prog.renderer);
    SDL_SetRenderDrawColor(prog.renderer, 60, 0, 60, 255);

    SDL_RenderPresent(prog.renderer);
    // 1000ms/60 -> 60fps
    SDL_Delay(16);
  }

  return 0;
}
