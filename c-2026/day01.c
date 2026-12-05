#include <stdio.h>
#include <stdlib.h>

#define BUFFER_SIZE 1024

int calculate_distance(char *buffer) {
	int distance_traveled = 0;
	char waypoints[6] = {'r','o','y','g','b','v'};

	for (int i = 0; buffer[i] != '\0'; i++) {
		char c = buffer[i];
		// printf("%c", c);
		if (c == '\n') {
			continue;
		}
		do {
			distance_traveled++;
		}
		while (c != waypoints[distance_traveled % 6]);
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
	int distance_traveled = 0;

	while (fgets(buffer, sizeof(buffer), fp) != NULL) {
		// printf("%s", buffer);
		distance_traveled = calculate_distance(buffer);
	}

	printf("Distance Traveled: %d\n", distance_traveled);

	fclose(fp);

	return EXIT_SUCCESS;
}
