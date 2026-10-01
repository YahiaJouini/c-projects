#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Arena {
  int used;
  int capacity;
  void *data;
} Arena;

void *arena_alloc(Arena *arena, int size) {
  void *data = NULL;
  if (size + arena->used <= arena->capacity) {
    // move through allocated buffer
    data = (char *)arena->data + arena->used;
    arena->used += size;
  }

  // return the address of which the type allocated in
  return data;
}

int main(void) {
  return 0;
}
