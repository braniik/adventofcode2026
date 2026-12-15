// AoC 2026 Day 5

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

unsigned long long press(unsigned long long value, const char *button) {
  char text[64];
  char from[32], to[32];

  unsigned long long number;

  if (strcmp(button, "[oct]") == 0) {
    snprintf(text, sizeof text, "%llo", value);
    return strtoull(text, NULL, 10);
  }

  if (strcmp(button, "[bksp]") == 0)
    return value / 10;

  if (sscanf(button, "[*%llu]", &number) == 1)
    return value * number;

  if (sscanf(button, "[/%llu]", &number) == 1)
    return value / number;

  if (sscanf(button, "[%31[0-9]->%31[0-9]]", from, to) == 2) {
    char screen[64];
    snprintf(screen, sizeof screen, "%llu", value);

    int out = 0;
    for (int i = 0; screen[i] != '\0';) {
      if (strncmp(&screen[i], from, strlen(from)) == 0) {
        strcpy(&text[out], to);
        out += strlen(to);
        i += strlen(from);
      } else {
        text[out++] = screen[i++];
      }
    }
    text[out] = '\0';
    return strtoull(text, NULL, 10);
  }

  sscanf(button, "[%31[0-9]]", to);
  if (value == 0)
    return strtoull(to, NULL, 10);
  snprintf(text, sizeof text, "%llu%s", value, to);
  return strtoull(text, NULL, 10);
}

int compare(const void *a, const void *b) {
  unsigned long long x = *(const unsigned long long *)a;
  unsigned long long y = *(const unsigned long long *)b;
  return (x > y) - (x < y);
}

int main(void) {
  char buttons[64][32];
  int button_count = 0;

  while (button_count < 64 && scanf("%31s", buttons[button_count]) == 1)
    button_count++;

  static unsigned long long found[300000];
  int found_count = 0;
  found[found_count++] = 0;

  int round_start = 0, round_end = 1;

  for (int round = 1; round <= 3; round++) {
    for (int i = round_start; i < round_end; i++)
      for (int b = 0; b < button_count; b++)
        found[found_count++] = press(found[i], buttons[b]);

    round_start = round_end;
    round_end = found_count;
  }

  qsort(found, found_count, sizeof found[0], compare);

  unsigned long long sum = 0;
  for (int i = 0; i < found_count; i++)
    if (i == 0 || found[i] != found[i - 1])
      sum += found[i];

  printf("%llu\n", sum);

  // for (int i = 0; i < button_count; i++)
  //  printf("9 %s -> %llu\n", buttons[i], press(9, buttons[i]));

  // for (int i = 0; i < button_count; i++)
  //   printf("%s\n", buttons[i]);

  // Part 2

  static int seen[10000];
  static int todo[10000];
  int todo_count = 0;

  seen[0] = 1;
  todo[todo_count++] = 0;

  while (todo_count > 0) {
    unsigned long long value = todo[--todo_count];

    for (int b = 0; b < button_count; b++) {
      unsigned long long next = press(value, buttons[b]);

      if (next > 9999 || seen[next])
        continue;

      seen[next] = 1;
      todo[todo_count++] = next;
    }
  }

  unsigned long long sum2 = 0;
  for (int n = 0; n <= 9999; n++)
    if (seen[n])
      sum2 += n;

  printf("Part 2: %llu\n", sum2);

  return 0;
}
