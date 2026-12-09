#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>

int main() {

	//printf("ran");
	
	int p1 = fork();
	int p2 = fork();

	// print fork values
	printf("%i %i\n", p1, p2);

	if (p1 == p2) {
		printf("+1\n");
	}

	return 0;

}
