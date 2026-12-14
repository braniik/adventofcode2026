// AoC 2026 Day 1

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#define MAX_ID 1000

static int count_ids(FILE *input, size_t id_counts[MAX_ID + 1]) {
  int id;

  while (fscanf(input, "%d", &id) == 1) {
    if (id < 0 || id > MAX_ID) {
      fprintf(stderr, "ID out of range: %d\n", id);
      return -1;
    }
    id_counts[id]++;
  }

  return 0;
}

static void find_most_common(const size_t id_counts[MAX_ID + 1],
                             int podium_ids[3], size_t podium_counts[3]) {
  for (int place = 0; place < 3; place++) {
    podium_ids[place] = 0;
    podium_counts[place] = 0;
  }

  for (int id = 0; id <= MAX_ID; id++) {
    size_t count = id_counts[id];

    if (count <= podium_counts[2])
      continue;

    int place = 2;
    while (place > 0 && count > podium_counts[place - 1]) {
      podium_ids[place] = podium_ids[place - 1];
      podium_counts[place] = podium_counts[place - 1];
      place--;
    }
    podium_ids[place] = id;
    podium_counts[place] = count;
  }
}

static void find_least_common(const size_t id_counts[MAX_ID + 1],
                              int podium_ids[3], size_t podium_counts[3]) {
  for (int place = 0; place < 3; place++) {
    podium_ids[place] = 0;
    podium_counts[place] = SIZE_MAX;
  }

  for (int id = 0; id <= MAX_ID; id++) {
    size_t count = id_counts[id];

    if (count == 0 || count >= podium_counts[2])
      continue;

    int place = 2;
    while (place > 0 && count < podium_counts[place - 1]) {
      podium_ids[place] = podium_ids[place - 1];
      podium_counts[place] = podium_counts[place - 1];
      place--;
    }
    podium_ids[place] = id;
    podium_counts[place] = count;
  }
}

static unsigned long long product_of(const int ids[3]) {
  return (unsigned long long)ids[0] * ids[1] * ids[2];
}

int main(int argc, char **argv) {
  FILE *input = stdin;

  if (argc > 1) {
    input = fopen(argv[1], "r");
    if (!input) {
      perror(argv[1]);
      return EXIT_FAILURE;
    }
  }

  size_t id_counts[MAX_ID + 1] = {0};
  int read_result = count_ids(input, id_counts);

  if (input != stdin)
    fclose(input);
  if (read_result != 0)
    return EXIT_FAILURE;

  int podium_ids[3];
  size_t podium_counts[3];

  find_most_common(id_counts, podium_ids, podium_counts);
  if (podium_counts[2] == 0) {
    fprintf(stderr, "need at least 3 different IDs\n");
    return EXIT_FAILURE;
  }
  printf("Part 1: %llu\n", product_of(podium_ids));

  find_least_common(id_counts, podium_ids, podium_counts);
  printf("Part 2: %llu\n", product_of(podium_ids));

  return EXIT_SUCCESS;
}
