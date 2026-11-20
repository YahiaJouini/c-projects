#include <SDL3/SDL.h>

#include <SDL3/SDL_video.h>

typedef struct {
  int width;
  int height;
  SDL_Window *window;
  SDL_Renderer *renderer;
} Program;

int init_program(Program *program);
void shutdown(Program *program, int exit_code);
