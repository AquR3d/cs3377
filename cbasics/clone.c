#include <stdio.h>
#include <string.h>

int main() {

	char name[1000];

	printf("Enter full name: ");

	fgets(name, 1000, stdin);

	int n = strlen(name);
	// strlen(name) returns length of string
	// printf("%c", name[i]) ouptut character at i in char array
	// putchar(name[i])

	// split the name into 2 shorter names for clones
	// a1b2c3 --> abc  123

	printf("Clone #1: ");

	for (int i = 0; i < n; i+=2) {
		putchar(name[i]);
	}

	printf("\nClone #2: ");

	for (int i = 1; i < n; i+=2) {
		putchar(name[i]);
	}

	printf("\n");
}
