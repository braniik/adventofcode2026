// AoC 2026 Day 2

#include <stdio.h>

int main(void) {
  int input_character;
  int current_color = 0;
  unsigned long long total_distance = 0;
  int color_counts[6] = {0};
  int letters_left = 0;

  while ((input_character = getchar()) != EOF) {
    int target_color;

    switch (input_character) {
    case 'r':
      target_color = 0;
      break;
    case 'o':
      target_color = 1;
      break;
    case 'y':
      target_color = 2;
      break;
    case 'g':
      target_color = 3;
      break;
    case 'b':
      target_color = 4;
      break;
    case 'v':
      target_color = 5;
      break;
    default:
      continue;
    }
    // printf("%c -> %d\n", input_character, target_color);

    color_counts[target_color]++;
    letters_left++;

    int steps_forward = (target_color - current_color + 6) % 6;
    if (steps_forward == 0)
      steps_forward = 6;

    total_distance += steps_forward;
    current_color = target_color;
  }

  printf("Part 1: %llu\n", total_distance);

  // printf("r%d o%d y%d g%d b%d v%d\n", color_counts[0], color_counts[1],
  // color_counts[2], color_counts[3], color_counts[4], color_counts[5]);
  //
  // Part 2:

  current_color = 0;
  unsigned long long total_distancepart2 = 0;

  while (letters_left > 0) {
    for (int distance = 6; distance >= 1; distance--) {
      int candidate_color = (current_color + distance) % 6;

      if (color_counts[candidate_color] > 0) {
        color_counts[candidate_color]--;
        letters_left--;
        total_distancepart2 += distance;
        current_color = candidate_color;
        break;
      }
    }
  }

  printf("Part 2: %llu\n", total_distancepart2);

  return 0;
}
