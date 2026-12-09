#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/wait.h>
int main(int argc, char* argv[]) {
	int n = atoi(argv[1]);
	for (int i = 0; i < n; i++) {
		if (fork() && fork()) break;
	}
	
	printf("Hello from %d! My parent is %d.\n", getpid(), getppid());
	wait(NULL); // wait for child #1
	wait(NULL); // wait for child #2
}
