#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <signal.h>
#include <string.h>

#define MAXLEN 1000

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
	int toboss[2]; 
	pipe(toboss); //index 0 will have read fd, index 1 will have write fd
	if (fork()) { //parent will be a true manager!
		close(toboss[1]); //parent will NOT write anything!
		//keep reading from pipe & do output
		//when there is nothing to read, exit.
		char readBuffer[MAXLEN] = {};
		int n=0, counter=0;
		while ((n = read(toboss[0], readBuffer, MAXLEN)) > 0) {
			counter++;
			readBuffer[n] = '\0'; //putting NULL char at the end ensures proper output
			printf(readBuffer);
		}
		printf("counter %d\n", counter);
		//if no solutions, output No solutions!
		if (!counter)
			puts("No solutions!");
		exit(0);
	}

	//reconfigure pipe in child - make std output go to pipe
	dup2(toboss[1], 1);
	close(toboss[0]); close(toboss[1]); //close pipe ids
	//going forward, when we write to std output, it is going to pipe!
	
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
	//oper5: we are going to write to standard output! (fd: 1)
	if (result == atoi(argv[argc-1])) {
		//print the equation!
		//.. for +,-,*,/ ...   = ...
		//char buffer[MAXLEN]; //do sprintf() followed by write()
		//char temp[MAXLEN]; //use this buffer in sprintf(), then concatenate 
							//to buffer...
		printf("%s ", argv[1]);
		//write(toboss[1], buffer, strlen(buffer));
		for(int i=0; i<numOperators; i++) {
			printf("%c %s ", operators[i], argv[i+2]);
			//write(toboss[1], buffer, strlen(buffer));
			//strcat(buffer, temp);
		}
		printf("= %s\n", argv[argc-1]);
		//sprintf(temp, "= %s\n", argv[argc-1]);
		//strcat(buffer, temp);
		//write the whole equation to the boss, using one write()
		//write(toboss[1], buffer, strlen(buffer));
	}

	/*
	//wait for all the children to finish
	//It is OK to have too many wait() 
	for(int i=0; i<3*numOperators; i++)
		wait(NULL); */
}
