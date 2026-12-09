#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include <sys/types.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/wait.h>

#define MAXLEN 1000

// command: "ls a.c b.c c.c d.c"
// args      0: "ls", 1: "a.c", 2: "b.c", 3: "c.c", 4: "d.c", 5: NULL
void runCommand(char *command) {
	char *args[MAXLEN];
	int index = 0;
	//tokenize command string: strtok()
	args[index] = strtok(command, " \n");
	while (args[index]) 
		args[++index] = strtok(NULL, " \n");

	//invoke execvp
	execvp(args[0], args);
	fprintf(stderr, "This is bad!\n");
	exit(1);
}

void runLoop(char *cmd1, char *cmd2) {

	//create 2 pipes
	int toparent[2], tochild[2];
	pipe(toparent);
	pipe(tochild);
	//fork()
	//reconfigure pipes for 0 and 1
	//runCommand()
	if (!fork()) {
		dup2(toparent[0], 0); //read from child: toparent[0]
		dup2(tochild[1],  1); //write to child: tochild[1]
		close(toparent[0]); close(toparent[1]);
		close(tochild[0]); close(tochild[1]);
		runCommand(cmd1);
	} else {
		dup2(tochild[0], 0); //read from parent: tochild[0]
		dup2(toparent[1], 1); //write to parent: toparent[1]
		close(toparent[0]); close(toparent[1]);
		close(tochild[0]); close(tochild[1]);
		runCommand(cmd2);
	}
}

void runLoop2(char *cmd1, char *cmd2, char *cmd3) {

	//create 3 pipes of communication for the 3 commands
	int to_cmd1[2], to_cmd2[2], to_cmd3[2];
	pipe(to_cmd1);
	pipe(to_cmd2);
	pipe(to_cmd3);

	// parent process is cmd1, makes child which is cmd2, makes grandchild which is cmd3.
	// does the hiearchy matter? i dont think so???????????????? but whatevah
	if (fork()) {
		// read from to_cmd1 pipe
		dup2(to_cmd1[0], 0);
		// write to to_cmd2 pipe
		dup2(to_cmd2[1], 1);
		// close all direct access to the made pipes.
		close(to_cmd1[0]); close(to_cmd1[1]);
		close(to_cmd2[0]); close(to_cmd2[1]);
		close(to_cmd3[0]); close(to_cmd3[1]);
		// run command with new pipe directions
		runCommand(cmd1);
	} else if (fork()) {
		// read from to_cmd2 pipe
		dup2(to_cmd2[0], 0);
		// write to to_cmd3 pipe
		dup2(to_cmd3[1], 1);
		// close all direct access to the made pipes.
		close(to_cmd1[0]); close(to_cmd1[1]);
		close(to_cmd2[0]); close(to_cmd2[1]);
		close(to_cmd3[0]); close(to_cmd3[1]);
		// run command with new pipe directions
		runCommand(cmd2);
	} else {
		// read from to_cmd3 pipe
		dup2(to_cmd3[0], 0);
		// write to to_cmd1 pipe
		dup2(to_cmd1[1], 1);
		// close all direct access to the made pipes.
		close(to_cmd1[0]); close(to_cmd1[1]);
		close(to_cmd2[0]); close(to_cmd2[1]);
		close(to_cmd3[0]); close(to_cmd3[1]);
		// run command with new pipe directions
		runCommand(cmd3);
	}
}
//behave like shell!
//keep asking the user for the next command & execute it using child process
// loop functionality: command1 = command2
int main() {
	char buffer[MAXLEN];
	while (1) {
		printf("Your wish is my command: ");
		fgets(buffer, MAXLEN, stdin);
		char *cmd1 = strtok(buffer, "=");
		char *cmd2 = strtok(NULL, "=");
		char *cmd3 = strtok(NULL, "\n");
		runLoop2(cmd1, cmd2, cmd3);
		//runLoop(cmd1, cmd2);
	}
}
