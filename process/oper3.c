#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <signal.h>

//myfork() does fork(), tries to take care of fork() failures
int myfork() {
	int pid = fork();
	if (pid >= 0)
		return pid;
	//fork() failure
	fprintf(stderr, "fork() failure.\n"); // System.err.println(..), cerr <<
	killpg(0, SIGKILL); //kill all the associated processes
}
//    index:  0 1 2  3 4 5
//Example: oper 5 2 10 7 6
//               ^ ^  ^ ==
//argc=6, numOperators=3 (argc-3?)
int main(int argc, char *argv[]) {
	//start with the first value
	int result = atoi(argv[1]);
	int numOperators = argc-3;
	char operators[numOperators] = {};

	for(int i=0; i<numOperators; i++) {
		//try each operator + - * /
		int operand = atoi(argv[i+2]);
		if (!myfork()) { //create a child, ask to take + path
			operators[i] = '+';
			result += operand;
		} else if (!myfork()) { //create 2nd child for - path
			operators[i] = '-';
			result -= operand;
		} else if (!myfork()) { //create 3rd child for * path
			operators[i] = '*';
			result *= operand;
		} else {    //parent process continues with / path
			operators[i] = '/';
			result /= operand;
		}
	}
	//if there is a match, 
	//print corresponding operators
	if (result == atoi(argv[argc-1])) {
		//print the equation!
		//.. for +,-,*,/ ...   = ...
		printf("%s ", argv[1]);
		for(int i=0; i<numOperators; i++)
			printf("%c %s ", operators[i], argv[i+2]);
		printf("= %s\n", argv[argc-1]);
	}

	//wait for all the children to finish
	//It is OK to have too many wait() 
	for(int i=0; i<3*numOperators; i++)
		wait(NULL);
}
