// AoC 2026 Day 6

#include <stdio.h>

void count_steps(int start, int neighbors[][4], int wire_count[], int dist[]) {
  static int queue[2027];
  int head = 0;
  int tail = 0;

  for (int id = 0; id <= 2026; id++)
    dist[id] = -1;

  dist[start] = 0;
  queue[tail++] = start;

  while (head < tail) {
    int light = queue[head++];

    for (int n = 0; n < wire_count[light]; n++) {
      int next = neighbors[light][n];
      if (dist[next] == -1) {
        dist[next] = dist[light] + 1;
        queue[tail++] = next;
      }
    }
  }
}

int main(void) {
  int light = 0;
  int number;
  static int neighbors[2027][4];
  static int wire_count[2027];

  while (scanf("%d", &number) == 1) {
    int after = getchar();

    if (after == '-') {
      light = number;
    } else {
      neighbors[light][wire_count[light]++] = number;
      neighbors[number][wire_count[number]++] = light;
      // printf("%d - %d\n", light, number);
    }
  }

  int with[5] = {0};
  for (int id = 0; id <= 2026; id++)
    if (wire_count[id] > 0)
      with[wire_count[id]]++;

  // printf("2 wires: %d, 3 wires: %d, 4 wires: %d", with[2], with[3], with[4]);

  static int wires_left[2027];
  static int removed[2027];
  static int peel[2027];
  int lights_left = 0;

  for (int id = 0; id <= 2026; id++) {
    wires_left[id] = wire_count[id];
    if (wire_count[id] > 0)
      lights_left++;
  }

  while (lights_left > 1) {
    int peel_count = 0;
    for (int id = 0; id <= 2026; id++)
      if (wire_count[id] > 0 && !removed[id] && wires_left[id] < 4)
        peel[peel_count++] = id;

    for (int p = 0; p < peel_count; p++) {
      int gone = peel[p];
      removed[gone] = 1;
      lights_left--;

      for (int n = 0; n < wire_count[gone]; n++)
        wires_left[neighbors[gone][n]]--;
    }
  }

  for (int id = 0; id <= 2026; id++)
    if (wire_count[id] > 0 && !removed[id])
      printf("%d\n", id);

  // Part 2
  int corner_a = 0;
  while (wire_count[corner_a] != 2)
    corner_a++;

  static int dist_a[2027];
  static int dist_b[2027];
  count_steps(corner_a, neighbors, wire_count, dist_a);

  int corner_b = -1;
  for (int id = 0; id <= 2026; id++)
    if (wire_count[id] == 2 && id != corner_a &&
        (corner_b == -1 || dist_a[id] < dist_a[corner_b]))
      corner_b = id;

  int last = dist_a[corner_b];
  count_steps(corner_b, neighbors, wire_count, dist_b);

  static int col[2027];
  static int row[2027];
  for (int id = 0; id <= 2026; id++) {
    row[id] = (dist_a[id] + dist_b[id] - last) / 2;
    col[id] = (dist_a[id] - dist_b[id] + last) / 2;
  }

  int turns[8][4] = {
      {1, 0, 0, 1},  {0, -1, 1, 0}, {-1, 0, 0, -1}, {0, 1, -1, 0},
      {-1, 0, 0, 1}, {1, 0, 0, -1}, {0, 1, 1, 0},   {0, -1, -1, 0},
  };
  int anchor_id[3] = {1, 2, 3};
  int anchor_x[3] = {47, 29, 56};
  int anchor_y[3] = {30, 59, 35};

  for (int t = 0; t < 8; t++) {
    int a = turns[t][0], b = turns[t][1], c = turns[t][2], d = turns[t][3];

    int shift_x = anchor_x[0] - (a * col[1] + b * row[1]);
    int shift_y = anchor_y[0] - (c * col[1] + d * row[1]);

    int fits = 1;
    for (int k = 1; k < 3; k++) {
      int id = anchor_id[k];
      if (a * col[id] + b * row[id] + shift_x != anchor_x[k] ||
          c * col[id] + d * row[id] + shift_y != anchor_y[k])
        fits = 0;
    }

    if (fits)
      printf("Part 2: %d,%d\n", a * col[2026] + b * row[2026] + shift_x,
             c * col[2026] + d * row[2026] + shift_y);
  }

  return 0;
}
