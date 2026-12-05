#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main (void) {
	FILE *file = fopen("day03-input.txt", "r");
	if (file == NULL) {
		perror("Error loading file");
		return EXIT_FAILURE;
	}
	
	//char **lines;
	char buffer[256];
	int count = 0;
	
	while (fgets(buffer, sizeof(buffer), file) != NULL) {
		// printf("%s", buffer);
		printf("%zu\n", strlen(buffer));
		count++;
	}

	printf("%d\n", count);

	fclose(file);
	return EXIT_SUCCESS;	
}
