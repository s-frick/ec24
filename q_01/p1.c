#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

#define CHUNK_SIZE 1024

int map[256] = {0};

void init_map() {
  map['A'] = 0;
  map['B'] = 1;
  map['C'] = 3;
}

int solve(char *input) {
  init_map();

  int sum = 0;
  for (size_t i = 0; i < strlen(input); i++) {
    sum += map[input[i]];
  }

  return sum;
}

/* *********** */
/* COMMON CODE */
/* *********** */
double now() {
  struct timespec t;
  clock_gettime(CLOCK_MONOTONIC, &t);

  return (long long)t.tv_sec * 1000 + t.tv_nsec / 1e6;
}

int main(void) {
#ifdef TEST
  char *input = "ABBAC";
#else
  FILE *fd = fopen("./inputs/q01_p1", "r");
  if (!fd) {
    perror("Datei konnte nicht geöffnet werden.");
    return 1;
  }

  char input[CHUNK_SIZE];
  size_t n;
  while ((n = fread(input, 1, CHUNK_SIZE, fd)) > 0)
    ;

  if (ferror(fd)) {
    perror("Fehler beim lesen.");
  }

  fclose(fd);
#endif /* ifdef TEST */

  double start = now();
  int solution = solve(input);
  double end = now();
  double timeInMs = end - start;

  printf("%d in %0.4fms\n", solution, timeInMs);
}
