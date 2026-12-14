// AoC 2026 - Day 3

#include <stdio.h>
#include <string.h>

char map[150][151];
int row_count = 0;
int column_count = 0;

int is_tree(int row, int col) {
  if (row < 0 || row >= row_count || col < 0 || col >= column_count)
    return 0;
  return map[row][col] == '#';
}

int main(void) {
  while (scanf("%150s", map[row_count]) == 1)
    row_count++;

  column_count = strlen(map[0]);

  int square_count = 0;

  for (int row = 0; row < row_count; row++) {
    for (int col = 0; col < column_count; col++) {
      if (map[row][col] != '#')
        continue;

      for (int size = 1; row + size < row_count && col + size < column_count;
           size++) {
        if (map[row][col + size] == '#' && map[row + size][col] == '#' &&
            map[row + size][col + size] == '#')
          square_count++;
      }
    }
  }

  printf("Part 1: %d\n", square_count);

  // Part 2
  int tilted_count = 0;

  for (int row = 0; row < row_count; row++) {
    for (int col = 0; col < column_count; col++) {
      if (map[row][col] != '#')
        continue;

      for (int down = 0; down < row_count; down++) {
        for (int right = 1; right < column_count; right++) {
          if (is_tree(row + down, col + right) &&
              is_tree(row + down + right, col + right - down) &&
              is_tree(row + right, col - down))
            tilted_count++;
        }
      }
    }
  }

  printf("Part 2: %d\n", tilted_count);

  return 0;
}
