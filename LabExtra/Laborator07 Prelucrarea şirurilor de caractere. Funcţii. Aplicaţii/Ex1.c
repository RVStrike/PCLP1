#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int is_palindrom (char * c, size_t count) {
	if (count == 0) return 0;

	for (size_t i = 0, j = count - 1; i < j; i++, j--) {
		while (c[i] == ' ') i++;
		while (c[j] == ' ') j--;
		if (i < j) {
			if(c[i] != c[j]) return 1;
		}
	}
	return 0;
}

int main () {
	size_t capacity = 8;
	size_t count = 0;
	char* c = malloc(capacity * sizeof(char));

	while (fgets(c + count, (int)(capacity - count), stdin) != NULL) {
		count += strlen(c + count);

		if(count > 0 && c[count-1] == '\n') {
			c[--count] = '\0';
			break;
		}

		if (count + 1 >= capacity) {

			capacity *= 2;

			char* temp = realloc(c, capacity * sizeof(char));
			if (!temp) {
				perror("Reallocatiobn failed");
				free(c);
				return 1;
			}
			c = temp;
		}
	}

	if(count + 1 != capacity) {
		char* temp = realloc(c, (count + 1) * sizeof(char));
		if (!temp) {
			perror("Shrink failed");
			free(c);
			return 1;
		}
		c = temp;
	}

	is_palindrom(c, count) == 0 ? printf("Is palindrom") : printf("Is not palindrom");
	free(c);
	return 0;
}
