#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include <sys/types.h>
#include <unistd.h>
#include <sys/stat.h>
#include <sys/wait.h>

//read all the quotes from quotes.txt
//when client asks for a motivational quote, select one randomly and send it out.

#define MAXQUOTES 10000
#define MAXLEN 1000

int n = 0; // num of commands
char *commands[MAXLEN];
int fds[MAXLEN][2];

//runs a simple command
//cmdname arg1 arg2 arg3 ...
void runCommand(char *command) {

	//fprintf(stderr, "running command %s\n", command);

	//split and assemble the arguments and invoke execvp()
	//use strtok(..)
	char* token = strtok(command, " \n");
	// i need to make a char** for the args.
	if (token == NULL) exit(1);
	//fprintf(stderr, "ran2");
	char *args[MAXLEN] = {};
	int i = 0;
	args[0] = token;
	while ( (token = strtok(NULL, " \n")) != NULL) {
		i++;
		args[i] = token;
		if (i >= MAXLEN) break; // too many arguments... lol
	}
	//fprintf(stderr, "ran");
	// now we have arguments, run execvp
	execvp(args[0], args);
}

//cmd0 | cmd1 | cmd2 | cmd3 | cmd4 ....
void child(int i) {
	//rewire pipes to 0 and 1 
	// ith cmd write to ith pipe
	// ith cmd read reads from i-1th pipe
	//
	//fprintf(stderr, "invokgin child with command %s\n", commands[i]);
	if (i > 0) {
		// if not the first pipe, reroute 0
		//fprintf(stderr, "dup2 on fds[%i][0] = %i\n", i-1, fds[i-1][0]);
		dup2(fds[i-1][0], 0);
	}

	if (i < n-1) {
		// if not the last command, reroute 1 to ith pipe
		//fprintf(stderr, "dup2 on fds[%i][1] = %i\n", i, fds[i][1]);
		dup2(fds[i][1], 1);
	}
	//do NOT rewire 0 for the first command - leave it as std input
	//do NOT rewrite 1 for the last command - leave it as std output
	for (int i = 0; i < n-1; i++) {
		close(fds[i][0]);
		close(fds[i][1]);
	}
	//close unnecessary pipes - for loop?
	//run ith command
	runCommand(commands[i]);
}

void processLine(char *line) {
	char *pipePtr = strchr(line, '|'); //does this command have | chars?
	char *equalPtr = strchr(line, '='); //does this command have =?
	if (pipePtr) { //not NULL - cmd1 | cmd2 | cmd3 ....
		//command has several sub-commands connected with pipes
		//setup commands array
		//setup pipes array
		// token the commands
		char *token = strtok(line, "|\n");
		n = 0; // num of commands
		while (n < MAXLEN && token != NULL) {
			commands[n] = token;
			//fprintf(stderr, "commnads[%i] = %s\n", n, commands[n]);
			token = strtok(NULL, "|\n");
			n++;
		}

		// setup pipes
		for (int i = 0; i < n-1; i++) {
			pipe(fds[i]);
			//fprintf(stderr, "pipe fds[%i][0] = %i\n", i, fds[i][0]);
			//fprintf(stderr, "pipe fds[%i][1] = %i\n", i, fds[i][1]);
		}

		//fprintf(stderr, "creating children...\n");

		//fork & create children --> invoke child(i) in a loop
		for (int i = 0; i < n-1; i++) {
			if (!fork()) {
				child(i);
			}
		}
		//cmd0 | cmd1 | cmd2 | cmd3 | cmd4 
		// invoke child(i) for the last command directly?
		child(n-1); // parent calls this and waits for child
	} else if (equalPtr) { 
		//command has = operator, so 2 commands --> 2 processes
		// obtain commands
		// with strtok
		char *token = strtok(line, "=\n");
		// first token should have first command
		if (!token) return; // if no command do nothing
		char *cmd1 = token;
		token = strtok(NULL, "=\n");
		if (!token) return;
		char* cmd2 = token;

		// now we have both commands
		// each other's inputs are each other's outputs
		// we need pipe
		int to_cmd1[2], to_cmd2[2];
		pipe(to_cmd1);
		pipe(to_cmd2);
		
		// run commands on separate processes
		if (fork()) {
			// command 1 is parent, because it needs to sned its input
			// to command 2.
			// close standard input and make standard input go to be read from cmd2
			dup2(to_cmd2[1], 1); // cmd1 standard write writes to tocmd2 write
			dup2(to_cmd1[0], 0); // cmd1 read reads from tocmd1 read
			close(to_cmd1[0]); close(to_cmd1[1]);
			close(to_cmd2[1]); close(to_cmd2[1]);
			runCommand(cmd1);
		} else {
			dup2(to_cmd1[1], 1); // cmd2 write writes to to_cmd1 write
			dup2(to_cmd2[0], 0); // cmd2 read reads from to_cmd2 read
			close(to_cmd1[0]); close(to_cmd1[1]);
			close(to_cmd2[1]); close(to_cmd2[1]);
			runCommand(cmd2);
		}
    } else 
		//it is a simple command, no pipe or = character
		runCommand(line);

	exit(0);
}

int main() {
	// load up all the quotes from quotes.txt - look at quoteserver.c for the code
	char *quotes[MAXQUOTES] = {};
	char line[MAXLEN] = {};


	//int my_fds[2];
	//pipe(my_fds);
	//fprintf(stderr, "my_fds[0] = %i, my_fds[1] = %i\n", my_fds[0], my_fds[1]);

	//printf("ran2\n");
	// open quotes file
	FILE *fp = fopen("quotes.txt","r");
	if (fp == NULL) exit(1);

	// read quotes into array
	int numQuotes = 0;
	while (numQuotes < MAXQUOTES && fgets(line, MAXLEN, fp) > 0) {
		// put line into quotes
		// is giving me the same quotes if i do
		quotes[numQuotes] = (char*)malloc(strlen(line)+1);
		strcpy(quotes[numQuotes], line);
		//quotes[numQuotes] = line;
		// and currently gives me segmentation fault instead RAHHHHHHHHHHHHHHH
		//puts(quotes[numQuotes]);
		numQuotes++;
	}

	fclose(fp);

	// infinite loop to serve the customer
	srand(time(NULL) + getpid());
	while (1) {
		//output a random quote to stderr
		fputs(quotes[rand()%numQuotes], stderr);
		fprintf(stderr, "# "); //show prompt to the user
		//get the user input -- command line
		fgets(line, MAXLEN, stdin);

		//spawn a child for taking care of it
		if (fork() == 0) 
			processLine(line);

		//wait the child to finish the job!
		wait(NULL);
	}

	// free quotes
	// for (int i = 0; i < numQuotes; i++) free(quotes[i]);
}
