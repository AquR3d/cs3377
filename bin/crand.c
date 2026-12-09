#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>
#include <sys/types.h>

int main(int argc, char *argv[]) {
	srand(time(NULL) + getpid());
	if (argc == 1) 
		printf("%d\n", rand() % 100 + 1);
	else if (argc == 3) {
		int low = atoi(argv[1]);
		int high = atoi(argv[2]);
		printf("%d\n", rand() % (high-low+1) + low);
	} else 
	 	fprintf(stderr, "Usage: %s [low high]\n", argv[0]);
}
