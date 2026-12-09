#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
	if (argc != 2) {
		fprintf(stderr, "Usage: mult2 <number>\n");
		exit(1);
	}
	int number = atoi(argv[1]);

	for(int i=1; i<=10; i++)
		printf("%3d * %3d = %5d\n", i, number, i*number);
}
