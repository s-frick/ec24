#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <time.h>

#define CHUNK_SIZE 1024

int map[256] = {0};

void init_map() {
  map['x'] = 0;
  map['A'] = 0;
  map['B'] = 1;
  map['C'] = 3;
  map['D'] = 5;
}

int solve(char *input) {
  init_map();

  int sum = 0;
  for (size_t i = 0; i + 2 < strlen(input); i += 3) {
    char fst = input[i];
    char snd = input[i + 1];
    char thd = input[i + 2];

    int n = 0;
    for (int j = i; j < i + 3; j++) {
      if (input[j] != 'x')
        n++;
    }
    if (n == 2)
      sum += 2;
    if (n == 3)
      sum += 6;
    sum += map[fst] + map[snd] + map[thd];

    // printf("fst: %c = %d, snd: %c = %d, thd: %c = %d, extra: %d == %d\n",
    // fst,
    //        map[fst], snd, map[snd], thd, map[thd], n == 0 ? 0 : (n - 1),
    //        sum);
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
  char *input = "xBxAAABCDxCC\0";
  printf("Using test input: %s\n", input);
#else
  FILE *fd = fopen("./inputs/q01_p3", "r");
  if (!fd) {
    perror("Datei konnte nicht geöffnet werden.");
    return 1;
  }

  fseek(fd, 0, SEEK_END);
  size_t filesize = ftell(fd);
  rewind(fd);

  char input[filesize + 1];
  size_t n = fread(input, 1, filesize, fd);
  input[n] = '\0';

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
