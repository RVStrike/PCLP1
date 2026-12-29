#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
	size_t n;
	scanf("%zu", &n);
	char** v = malloc (n * sizeof(char*));
	if(!v) {
		return 1;
	}
	for (size_t i = 0; i < n; i++) {
		v[i] = malloc(51 * sizeof(char));
		if(!v[i]) {
			for (size_t j = 0; j < i; j++) {
				free(v[j]);
			}
			free(v);
			return 1;
		}
	}
	long long cioco[n];
	for (size_t i = 0; i < n; i++) {
		size_t count = 0;
		scanf("%s", v[i]);
		count = strlen(v[i]);
		char *temp = realloc(v[i], (count + 1) * sizeof(char));
		if(!temp) return 1;
		v[i] = temp;
		if(v[i][count-1] == 'L') {
			cioco[i] = -1;
			continue;
		}
		cioco[i] = 1;
		for(int j = (int)count - 1; j >= 0; j--) {
			if(v[i][j] == 'S') {
				cioco[i] = cioco[i]*2+1;
			}
			if(v[i][j] == 'L') {
				cioco[i] += 1;
			}
		}
	}
	for(size_t i = 0; i < n; i++) {
		free(v[i]);
		printf("%lld\n", cioco[i]);
	}
	free(v);
	return 0;
}
