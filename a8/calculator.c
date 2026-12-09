#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <stdlib.h>

#define MAXLEN 1000

char operators[100];
int fds[201][2];
int operatorCount=0;
int numPipes=0;

void child(int index) { // operators[index] specifies the operator for this child
	//CODE HERE!
	//reconfigure appropriate pipes (plumbing) to fds 0, 3 and 1
	// write to 0 and 3, and read from 1, 0 will have a, 3 will have b, 1 will have a operator b.
	// we want when we write that 
	dup2(fds[2*index][0], 0);
	dup2(fds[2*index+1][0], 3);
	dup2(fds[2*index+2][1], 1);
	// mysum: 0, 1, 2 --> 2*index, 2*index+1, 2*index+2
	//close all pipes! IF missed, you will end up with lot of orphans! 
	for (int i = 0; i < numPipes; i++) {
		if (i == 2*index) {
			close(fds[i][1]);
		} else if (i == 2*index+1) {
			close(fds[i][1]);
		} else if (i == 2*index+2) {
			close(fds[i][0]);
		} else {
			close(fds[i][0]);
			close(fds[i][1]);
		}
	}
	// operators[index] +         -        *            /
	// execl            add       subtract multiply    divide
	switch(operators[index]) {
		case '+': execl("./add", "add", NULL);
		case '-': execl("./subtract", "subtract", NULL);
		case '*': execl("./multiply", "multiply", NULL);
		case '/': execl("./divide", "divide", NULL);
	}
	//printf() is bad idea! --> fprintf(stderr, "...\n",
	fprintf(stderr, "something went wrong chat.\n");
	exit(1);
}

int main(int argc, char *argv[]) {
	char line[MAXLEN], *temp;

	if (argc < 2) {
		fprintf(stderr, "Usage: %s <filename>\n", argv[0]);
		exit(1);
	}

	FILE *dataFile = fopen(argv[1], "r");
	//read the first line - it contains the configuration
	fgets(line, MAXLEN, dataFile); 

	// sample content for line: a + b - c
	strtok(line, " \n"); //skip the symbol representing variable/parameter
	while (temp = strtok(NULL, " \n")) {
		operators[operatorCount] = temp[0];
		//printf("operator: %c\n", operators[operatorCount]);
		operatorCount++;
		strtok(NULL, " \n"); //skip the symbol representing variable/parameter
	}

	//create the necessary # of pipes
	numPipes = operatorCount * 2 + 1;

	//CODE HERE!
	//loop: create that many pipes (numPipes) -- all pipes are created!
	for (int i = 0; i < numPipes; i++) {
		pipe(fds[i]);
	}
	//loop: create that many children (operatorCount) - each one invokes child(i)
	for (int i = 0; i < operatorCount; i++) {
	
		if (!fork()) {
			// child process calls method
			child(i); // should end child here.
		}

		// parent continues making children... woah o.O what a busy parent ykwim <.<
	}
	//proceed to read data from the file and keep pumping them into pipes and read result 
	//while (fscanf(dataFile, "%d", &value) > 0)
	int value;
	while (fscanf(dataFile, "%d", &value) > 0) {
		//  write it to first pipe
		write(fds[0][1], &value, sizeof(int));
		//	use loop to read remaining data in that line & keep pumping to pipes: for i --> pipe 2*i+1
		for (int i = 0; i < operatorCount; i++) {
			// read next number
			if (fscanf(dataFile, "%d", &value) < 0) {
				// if reading fails... just skip this... it shouldn't fail though.. right?
			}
			// write value to pipe
			write(fds[2*i+1][1], &value, sizeof(int));
			// this will give the child it's parameters to compute, and pass to the next child, in which that child
			// will wait for us to give the next parameter
		}
		//	read the final result from the final pipe (numPipes-1) & print
		read(fds[numPipes-1][0], &value, sizeof(int));
		fprintf(stdout, "%d\n", value);
	}

	// close pipes for parent
	for (int i = 0; i < numPipes; i++) {
		close(fds[i][0]);
		close(fds[i][1]);
	}
}












