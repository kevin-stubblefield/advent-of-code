#include <stdio.h>
#include <stdlib.h>

#define BUFFER_SIZE 1024

int calculate_distance_part_one(char *buffer) {
  int distance_traveled = 0;
  char waypoints[6] = {'r', 'o', 'y', 'g', 'b', 'v'};

  for (int i = 0; buffer[i] != '\0'; i++) {
    char c = buffer[i];
    // printf("%c", c);
    if (c == '\n' || c == '\r') {
      continue;
    }
    do {
      distance_traveled++;
    } while (c != waypoints[distance_traveled % 6]);
  }

  return distance_traveled;
}

int calculate_distance_part_two(char *buffer) {
  int counts[6] = {0};
  int distance_traveled = 0;

  for (int i = 0; buffer[i] != '\0'; i++) {
    switch (buffer[i]) {
    case 'r':
      counts[0]++;
      break;
    case 'o':
      counts[1]++;
      break;
    case 'y':
      counts[2]++;
      break;
    case 'g':
      counts[3]++;
      break;
    case 'b':
      counts[4]++;
      break;
    case 'v':
      counts[5]++;
      break;
    }
  }

  for (int i = 0; i < 6; i++) {
    if (counts[i] > 0) {
      distance_traveled += (counts[i] * 6 - 1);
    }
  }

  return distance_traveled;
}

int main(int argc, char *argv[]) {
  if (argc != 2) {
    fprintf(stderr, "Usage: %s <input file>\n", argv[0]);
    return EXIT_FAILURE;
  }

  char *file_name = argv[1];
  FILE *fp = fopen(file_name, "r");
  if (fp == NULL) {
    perror("Failed to load file");
    return EXIT_FAILURE;
  }

  char buffer[BUFFER_SIZE];
  int distance_traveled_one = 0;
  int distance_traveled_two = 0;

  while (fgets(buffer, sizeof(buffer), fp) != NULL) {
    // printf("%s", buffer);
    distance_traveled_one = calculate_distance_part_one(buffer);
    distance_traveled_two = calculate_distance_part_two(buffer);
  }

  printf("Distance Traveled Part 1: %d\n", distance_traveled_one);
  printf("Distance Traveled Part 2: %d\n", distance_traveled_two);

  fclose(fp);

  return EXIT_SUCCESS;
}
