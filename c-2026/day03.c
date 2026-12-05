#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char **split_lines(char *buffer, size_t size, size_t *out_count) {
	if (size == 0) {
		*out_count = 0;
		return NULL;
	}

	size_t count = 0;
	for (size_t i = 0; i < size; i++) {
		if (buffer[i] == '\n') {
			count++;
		}
	}

	if (buffer[size - 1] != '\n') {
		count++;
	}

	char **lines = malloc(count * sizeof(char *));
	if (lines == NULL) {
		*out_count = 0;
		return NULL;
	}

	size_t line_idx = 0;
	lines[line_idx++] = buffer;

	for (size_t i = 0; i < size; i++) {
		if (buffer[i] == '\n') {
			buffer[i] = '\0';
		
			if (i > 0 && buffer[i - 1] == '\r') {
				buffer[i - 1] = '\0';
			}

			if (i + 1 < size) {
				lines[line_idx++] = &buffer[i + 1];
			}
		}
	}

	*out_count = line_idx;
	return lines;
}

int main (void) {
	FILE *file = fopen("day03-input.txt", "r");
	if (file == NULL) {
		perror("Error loading file");
		return EXIT_FAILURE;
	}
	
	fseek(file, 0, SEEK_END);
	long file_size = ftell(file);
	rewind(file);

	char *buffer = malloc(file_size + 1);
	size_t bytes_read = fread(buffer, sizeof(char), file_size, file);
	buffer[bytes_read] = '\0';
	
	size_t line_count;
	char **lines = split_lines(buffer, bytes_read, &line_count);

	for (size_t i = 0; i < line_count; i++) {
		printf("Line %zu: %s\n", i + 1, lines[i]);
	}

	fclose(file);
	return EXIT_SUCCESS;	
}
