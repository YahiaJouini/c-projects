#include <stdio.h>
#include <stdlib.h>
#define CHUNK_SIZE 1024 * 8 // 8KB

// tee reads from standard input and write to standard output and files

int main(int argc, char **argv) {

  FILE *output_file = NULL;

  if (argc > 1) {
    output_file = fopen(argv[1], "a");
    if (!output_file) {
      perror("fopen failed");
      return 1;
    }
  }

  char *buffer = NULL;
  buffer = malloc(CHUNK_SIZE);
  if (!buffer) {
    perror("malloc failed");
    return 1;
  }

  size_t bytes_read = 0;

  // read from stdin
  while ((bytes_read = fread(buffer, sizeof(char), CHUNK_SIZE, stdin)) > 0) {
    // since piped programs in linux run concurrnetly, piping in chunks works
    fwrite(buffer, sizeof(char), bytes_read, stdout);

    if (output_file) {
      fwrite(buffer, sizeof(char), bytes_read, output_file);
    }
  }

  // check why the loop exited
  if (ferror(stdin)) {
    fprintf(stderr, "Error reading from stdin\n");
  }

  free(buffer);
  if (output_file) {
    fclose(output_file);
  }

  return 0;
}
