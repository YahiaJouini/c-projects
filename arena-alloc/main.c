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

typedef struct Thing {
  int value;
  char *description;
  struct Thing *next;
} Thing;

Thing *createThing(Thing *tail, int value, Arena *arena) {
  Thing *new_thing = arena_alloc(arena, sizeof(Thing));
  memset(new_thing, 0, sizeof(Thing));
  new_thing->value = value;
  new_thing->description = arena_alloc(arena, sizeof(char) * 30);
  sprintf(new_thing->description, "Modified with value %d", value);
  // tail will always point to this
  new_thing->next = NULL;

  tail->next = new_thing;
  return new_thing;
}

int main(void) {

  // initial size of 6 things (one for head and 5 createThing)
  int initial_size = (sizeof(Thing) + sizeof(char) * 30) * 6;

  Arena arena = {
      .used = 0, .data = malloc(initial_size), .capacity = initial_size};

  Thing *list = arena_alloc(&arena, sizeof(Thing));
  memset(list, 0, sizeof(Thing));

  Thing *tail = list;

  tail = createThing(tail, 12, &arena);
  tail = createThing(tail, 20, &arena);
  tail = createThing(tail, 31, &arena);
  tail = createThing(tail, 12, &arena);
  tail = createThing(tail, 1013, &arena);

  Thing *curr = list;

  while (curr != NULL) {
    printf("Curr : %s \n", curr->description);
    curr = curr->next;
  }

  // if we are using arena constantly instead of free we can't just hit
  // arena.used = 0
  free(arena.data);

  return 0;
}
