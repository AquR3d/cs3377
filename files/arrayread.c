#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>

int main(int argc, char *argv[]) {

	//read the data from simple.out
	FILE* bfp = fopen("array.out", "rb");

	//read the length first, then read the char array
	//read one char at a time, until you see \0
	int n=0;
	fread(&n, sizeof(int), 1, bfp);
	int* arr = (int*) malloc(sizeof(int) * n);
	fread(arr, sizeof(int), n, bfp);

	//printf("%i ", n);

	for (int i = 0; i < n; i++) {
		printf("%i ", arr[i]);
	}

	//do {
		//read(fd, &name[i], 1);
	//} while (name[i++]);
	
	fclose(bfp);
	printf("\n");

}
