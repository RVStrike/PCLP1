/*
	Să se citească un vector v de n cuvinte (alocat dinamic). Să se implementeze funcția sort_strings:

	sortează vector-ul de stringuri astfel;
	- crescator dupa lungimea acestora
	- in caz de egalitate, se va aplica criteriul lexicografic.
	n = nr de stringuri
	v = vector de stringuri
	void sort_strings(int n, char **v);
 */


#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void swap(char **v1, char **v2) {
	char* temp = *v1;
	*v1 = *v2;
	*v2 = temp;
}

void sort_strings(int n, char** v) {
	for (size_t i = 0; i < n - 1; i ++) {
		bool swapped = false;
		for (size_t j = 0; j < n-i-1; j++) {
			size_t a = strlen(v[j]);
			size_t b = strlen(v[j+1]);
			if(a > b) {
				swap(&v[j], &v[j+1]);
				swapped = true;
			}
			else if (a == b) {
				if(v[j] ==v[j+1]) continue;
				if (strcmp(v[j], v[j+1]) > 0) {
					swap(&v[j], &v[j+1]);
					swapped = true;
				}
			}
		}
		if(!swapped) break;
	}
}

int main() {
	size_t n;
	scanf("%zu", &n);

	int chr;
	while((chr = getchar()) != '\n' && chr != EOF);
	char** v = malloc( n * sizeof(char*));
	if (!v) {
		perror("Allocation failed");
		return 1;
	}
	size_t capacity = 8;
	size_t count = 0;

	char* s = malloc(capacity * sizeof(char));
	if(!s) {
		perror("Allocation failed");
		free(v);
		return 1;
	}

	while (fgets(s + count, (int)(capacity - count), stdin)) {
		count += strlen(s + count);

		if(count > 0 && s[count-1]=='\n') {
			s[--count] = '\0';
			break;
		}

		if(count == capacity - 1) {
			capacity *= 2;
			char* temp = realloc(s, capacity*sizeof(char));
			if (!temp) {
				perror("Reallocation failed");
				free(s);
				free(v);
				return 1;
			}
			s = temp;
		}
	}

	if(count != capacity) {
		char* temp = realloc(s, (count+1)*sizeof(char));
		if (!temp) {
			perror("Reallocation failed");
			free(s);
			free(v);
			return 1;
		}
		s = temp;
	}

	char* p = strtok(s, " ");

	for (size_t i = 0; i < n; i++) {
		v[i] = malloc( (strlen(p) + 1) * sizeof(char));
		if(!v[i]) {
			perror("Allocation failed");
			free(s);
			for (size_t j = 0; j < i; j++) {
				free(v[j]);
			}
			free(v);
			return 1;
		}
		sprintf(v[i], "%s", p);
		p = strtok(NULL, " ");
	}

	free(s);

	sort_strings(n, v);

	for (size_t i = 0; i < n; i++) {
		printf("%s\n", v[i]);
		free(v[i]);
	}
	free(v);
	return 0;
}
