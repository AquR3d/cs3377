#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>

int main(int argc, char *argv[]) {
	int* arr;

	// read from command line
	arr = (int*) malloc(sizeof(int) * (argc-1));
	// calloc initializes with null
	for (int i = 1; i < argc; i++) {
		arr[i-1] = atoi(argv[i]);
	}

	int n = argc-1;

	//store all of them in binary file using C library
	FILE *bfp = fopen("array.out", "wb");
	fwrite(&n, sizeof(int), 1, bfp);
	fwrite(arr, sizeof(int), argc-1, bfp);
	fclose(bfp);

	free(arr);
}

	//while ((n = read(STDIN_FILENO, buf, limit)) > 0)
	//		write(STDOUT_FILENO, buf, n);
