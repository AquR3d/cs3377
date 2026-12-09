#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

const int MAXLEN = 10000;

void run_cmd(char *cmd) {
	// max 20 args
	char* args[20];

	int i = 0;

	// strtoken
	args[i++] = strtok(cmd, " ");

	// read arguments from cmd
	while((args[i++] = strtok(NULL, " ")) != NULL);

	//printf("%s ", args[0]);
	// run command with its args
	execvp(args[0], args);
	fprintf(stderr, "Cannot run %s\n", args[0]);
	exit(1);
}

int main(int argc, char* argv[]) {
	// make pipe
	int fds[2] = {0, 0};
	pipe(fds);

	// printf("%s %s", argv[1], argv[2]);

	// make cmd_2 parent, wait for cmd_1 child
	if (!fork()) {
		// child run command and get output
		// change pipes
		dup2(fds[1], 1);
		close(fds[0]);
		close(fds[1]);
		// do command
		run_cmd(argv[1]);
	} else {
		dup2(fds[0], 0);	
		close(fds[0]);
		close(fds[1]);
		run_cmd(argv[2]);
	}

	return 0;
}
