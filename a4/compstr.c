#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

const int MAX_CHAR = 100;
int main(int argc, char* argv[]) {
	
	// get input
	printf("Enter first string: ");
	char str1[MAX_CHAR];

	fgets(str1, MAX_CHAR, stdin);

	// get second input
	printf("Enter second string: ");
	char str2[MAX_CHAR];

	fgets(str2, MAX_CHAR, stdin);

	// iterate, we have 2 space offsets, so i and j = m the length if both spaceless strings are same
	int i = 0, j = 0;
	// create indices for strings
	// while we are not at the end of either string
	while (!(str1[i] == '\0' && str2[j] == '\0')) {
		// space is good
		if (str1[i] == ' ') {
			// increment i
			i++;
			continue;
		}
		if (str2[j] == ' ') {
			j++;
			continue;
		}

		// otherwise... if different character, ggs
		if (tolower(str1[i]) != tolower(str2[j])) {
			printf("Both strings are different!\n");
			return 0;
		}

		i++;
		j++;
	}

	// pritn both are same
	printf("Both strings are the same!\n");

	return 0;
}
