// AoC 2026 Day 4

#include <stdio.h>
#include <string.h>

int shortest_pattern(char *barcode, int length) {
  int pattern;

  for (pattern = 1; pattern <= length; pattern++) {
    int works = 1;

    for (int pile = 0; pile < pattern && works; pile++) {
      char pile_color = '?';

      for (int i = pile; i < length; i += pattern) {
        if (barcode[i] == '?')
          continue;
        if (pile_color == '?')
          pile_color = barcode[i];
        else if (barcode[i] != pile_color) {
          works = 0;
          break;
        }
      }
    }

    if (works)
      break;
  }

  return pattern;
}

int main(void) {
  char barcode[4096];
  static char long_barcode[32768];
  int long_length = 0;
  unsigned long long total = 0;

  while (scanf("%4095s", barcode) == 1) {
    // printf("%s\n", barcode);

    int length = strlen(barcode);
    int pattern = shortest_pattern(barcode, length);

    // printf("%s -> %d\n", barcode, pattern);
    total += pattern;

    memcpy(long_barcode + long_length, barcode, length);
    long_length += length;
  }

  printf("Part 1: %llu\n", total);
  printf("Part 2: %d\n", shortest_pattern(long_barcode, long_length));

  return 0;
}
