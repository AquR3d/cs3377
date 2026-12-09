#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main(int argc, char* argv[]) {

	// im testing dup2 i dont understand it
	int fds[2][2] = {};
	pipe(fds[0]);
	pipe(fds[1]);
	// oldfd, newfd
	dup2(0, fds[0][1]);
	dup2(0, fds[1][1]);


	int value;
	if (!fork()) {
		// i wanna see what happens when 2 children write to their pipes that are dup2's to the same pipe
		value = getpid();
		write(fds[0][1], &value, sizeof(int));
		putchar('\n');
	} else if (!fork()) {
		value = getpid();
		write(fds[1][1], &value, sizeof(int));
		putchar('\n');
	} else {
		// idk
	}


	exit(0);
}
