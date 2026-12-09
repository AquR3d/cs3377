#include <stdio.h>
#include <stdlib.h>
#include <string.h>

//Example Usage: add 10 20 30 40       <- argv array size (argc): 5
//        index:   0  1  2  3  4
int main(int argc, char *argv[]) {
	// for each argument...
	for (int i = 1; i < argc; i++) {
		if (strlen(argv[i]) != 5) {
			printf("Bad!\n");
			exit(0);
		}
	}
	printf("Good!\n");
}
