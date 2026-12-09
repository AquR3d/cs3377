#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>

int main(int argc, char* argv[]) {
	int n = atoi(argv[1]);
	for (int i = 0; i < n; i++) {
		// if not parent fork, dont fork
		
		if (!fork()) break;
	}
	
	printf("Hello from %d! I am parent. My parent is %d.\n", getpid(), getppid());
}
